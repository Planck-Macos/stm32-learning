#include "can_bus.h"

/*
 * 这里定义了两个测试用的CAN报文ID：
 * - CAN_ID_1：标准帧或扩展帧1
 * - CAN_ID_2：标准帧或扩展帧2
 * 你可以根据实际总线上的ID修改这两个值。
 */
#define CAN_ID_1            (0x123)
#define CAN_ID_2            (0x456)

/* 帧类型：标准帧(CAN_ID_STD)还是扩展帧(CAN_ID_EXT) */
#define CAN_ID_1_IDE        (CAN_ID_STD)
#define CAN_ID_2_IDE        (CAN_ID_EXT)

/* 传输类型：数据帧(CAN_RTR_DATA)还是远程请求帧(CAN_RTR_REMOTE) */
#define CAN_ID_1_RTR        (CAN_RTR_DATA)
#define CAN_ID_2_RTR        (CAN_RTR_DATA)

/*
 * 这里根据不同的帧类型计算滤波器中需要写入的32位格式值。
 * STM32 CAN滤波器寄存器的格式在HAL底层会使用以下方式解析：
 * - 标准帧ID：需左移21位
 * - 扩展帧ID：需左移3位
 * 这是因为滤波寄存器中ID位置的位偏移不同。
 */
#if CAN_ID_1_IDE == CAN_ID_STD
#define CAN_ID_1_FILTER_BIT    ((CAN_ID_1 << 21) | CAN_ID_1_RTR | CAN_ID_1_IDE)
#else
#define CAN_ID_1_FILTER_BIT    ((CAN_ID_1 << 3) | CAN_ID_1_RTR | CAN_ID_1_IDE)
#endif

#if CAN_ID_2_IDE == CAN_ID_EXT
#define CAN_ID_2_FILTER_BIT    ((CAN_ID_2 << 21) | CAN_ID_2_RTR | CAN_ID_2_IDE)
#else
#define CAN_ID_2_FILTER_BIT    ((CAN_ID_2 << 3) | CAN_ID_2_RTR | CAN_ID_2_IDE)
#endif

/*
 * SAS_Data_t结构体用于保存解析后的SAS（转向助力系统）数据。
 * 这里假设CAN数据格式如下：
 * data[0..1] 角度
 * data[2]    速度
 * data[3]    标定和故障标志
 * data[4]    校验和 + 消息计数器
 * data[5..6] 高精度速度
 */
typedef struct
{
    float lws_angle;        // 转向角度，单位0.1度
    uint16_t lws_speed;     // 转向速度，单位为4度/秒的倍数
    uint8_t cal_status;     // 标定状态（0：未标定，1：已标定）
    uint8_t failure_status; // 故障状态（0：正常，1：故障）
    uint8_t checksum;       // 报文校验和（4位）
    uint8_t msg_counter;    // 报文计数器（4位）
    uint16_t lws_speed_high;// 高精度转向速度
} SAS_Data_t;

/* 全局SAS数据结构，用于保存最后一次解析结果 */
SAS_Data_t sas_data = {0};

/*
 * 初始化CAN外设相关设置：
 * - 配置滤波器
 * - 开启接收中断
 * - 启动CAN外设
 */
void CAN_Init(void)
{
    CAN_FilterTypeDef filter;

    /* 1. 选择将接收消息存放到FIFO0 */
    filter.FilterFIFOAssignment = CAN_FILTER_FIFO0;

    /* 2. 选择滤波器编号，一般从0开始 */
    filter.FilterBank = 0;

    /* 3. 选择滤波模式：
     *    CAN_FILTERMODE_IDLIST：列表模式，只有指定的ID才能通过
     *    CAN_FILTERMODE_IDMASK：掩码模式，可以设置允许的ID范围
     */
    filter.FilterMode = CAN_FILTERMODE_IDLIST;

    /* 4. 滤波器位宽：32位模式
     *    32位模式可用于同时指定ID、RTR和IDE信息
     */
    filter.FilterScale = CAN_FILTERSCALE_32BIT;

    /* 5. 启用滤波器 */
    filter.FilterActivation = ENABLE;

    /*
     * 由于使用列表模式，STM32 HAL会把FilterId写入第一条ID，
     * 把FilterMask当作第二条ID来处理，因此这里写入两个ID值。
     */
    filter.FilterIdHigh = (CAN_ID_1_FILTER_BIT >> 16) & 0xffff;
    filter.FilterIdLow = CAN_ID_1_FILTER_BIT & 0xffff;
    filter.FilterMaskIdHigh = (CAN_ID_2_FILTER_BIT >> 16) & 0xffff;
    filter.FilterMaskIdLow = CAN_ID_2_FILTER_BIT & 0xffff;

    /* 6. 配置CAN滤波器 */
    HAL_CAN_ConfigFilter(&hcan, &filter);

    /* 7. 使能CAN接收中断：当FIFO0有消息时触发回调 */
    HAL_CAN_ActivateNotification(&hcan, CAN_IT_RX_FIFO0_MSG_PENDING);

    /* 8. 启动CAN外设 */
    HAL_CAN_Start(&hcan);
}

/*
 * 解析接收到的CAN数据包，将原始字节转换为SAS数据结构。
 * data: 指向8字节CAN数据区
 * sas: 指向用于保存解析结果的结构体
 */
void jiexiCAN(uint8_t *data, SAS_Data_t *sas)
{
    /* data[0]和data[1]组合成16位值，乘以0.1得到角度 */
    sas->lws_angle = ((data[0] << 8) | data[1]) * 0.1f;

    /* data[2]为速度原始值，乘以4得到实际速度 */
    sas->lws_speed = data[2] * 4;

    /* data[3]的第6位为标定标志，第7位为故障标志 */
    sas->cal_status = (data[3] >> 6) & 0x01;
    sas->failure_status = (data[3] >> 7) & 0x01;

    /* data[4]低4位为校验和，高4位为消息计数器 */
    sas->checksum = data[4] & 0x0f;
    sas->msg_counter = (data[4] >> 4) & 0x0f;

    /* data[5]和data[6]组合形成高精度速度 */
    sas->lws_speed_high = ((data[5] & 0x03) << 8) | data[6];
}

/*
 * 计算校验和算法：
 * 1) 对前4字节做异或
 * 2) 将结果高4位和低4位异或
 * 3) 再与消息计数器异或
 * 4) 只保留最低4位作为最终校验值
 */
uint8_t check_sum(uint8_t *data, uint8_t SASMsgCnt)
{
    uint8_t temp_result = data[0] ^ data[1] ^ data[2] ^ data[3];
    uint8_t higher_nibble = (temp_result >> 4) & 0x0f;
    uint8_t lower_nibble = temp_result & 0x0f;
    return (higher_nibble ^ lower_nibble ^ SASMsgCnt) & 0x0f;
}

/*
 * 发送一条CAN消息。
 * id: 消息ID
 * id_flag: 0表示标准帧，1表示扩展帧
 * dat: 指向8字节数据缓存
 */
void CAN_Send(uint32_t id, uint8_t id_flag, uint8_t *dat)
{
    CAN_TxHeaderTypeDef header;
    uint32_t mailbox = 0;

    if (id_flag == 1)
    {
        /* 扩展帧ID */
        header.ExtId = id;
        header.IDE = CAN_ID_EXT;
    }
    else
    {
        /* 标准帧ID */
        header.StdId = id;
        header.IDE = CAN_ID_STD;
    }

    /* 数据帧 */
    header.RTR = CAN_RTR_DATA;
    /* 数据长度固定为8字节 */
    header.DLC = 8;

    /* 发送消息，mailbox用于返回发送邮箱编号 */
    HAL_CAN_AddTxMessage(&hcan, &header, dat, &mailbox);
}

/*
 * CAN接收中断回调函数：
 * 当FIFO0中有消息时，HAL会调用此回调。
 */
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
    CAN_RxHeaderTypeDef rx_header;
    uint8_t rx_data[8] = {0x00};

    /* 读取FIFO0中的消息头和数据 */
    if (HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &rx_header, rx_data) == HAL_OK)
    {
        if (rx_header.IDE == CAN_ID_STD)
        {
            /* 标准帧输出 */
            printf("ID: 0x%03x, Data: %02x %02x %02x %02x %02x %02x %02x %02x\r\n",
                   rx_header.StdId,
                   rx_data[0], rx_data[1], rx_data[2], rx_data[3],
                   rx_data[4], rx_data[5], rx_data[6], rx_data[7]);
        }
        else if (rx_header.IDE == CAN_ID_EXT)
        {
            /* 扩展帧输出 */
            printf("ID: 0x%08x, Data: %02x %02x %02x %02x %02x %02x %02x %02x\r\n",
                   rx_header.ExtId,
                   rx_data[0], rx_data[1], rx_data[2], rx_data[3],
                   rx_data[4], rx_data[5], rx_data[6], rx_data[7]);
        }

        /* 解析收到的数据为SAS结构体 */
        jiexiCAN(rx_data, &sas_data);

        /* 计算校验和并打印结果 */
        uint8_t calculated_checksum = check_sum(rx_data, sas_data.msg_counter);
        printf("SAS Data:\r\n");
        printf(" Angle: %.1f°\r\n", sas_data.lws_angle);
        printf(" Speed: %d°/s\r\n", sas_data.lws_speed);
        printf(" Calibration: %s\r\n", sas_data.cal_status ? "Calibrated" : "Not Calibrated");
        printf(" Status: %s\r\n", sas_data.failure_status ? "Valid" : "Invalid");
        printf(" Checksum: 0x%X (Calculated: 0x%X) %s\r\n",
               sas_data.checksum, calculated_checksum,
               sas_data.checksum == calculated_checksum ? "OK" : "ERROR");
        printf(" Counter: %d\r\n", sas_data.msg_counter);
        printf(" High Speed: %d°/s\r\n", sas_data.lws_speed_high);
        printf("\r\n");
    }
}

/*
 * 简单测试函数：
 * 1) 初始化CAN
 * 2) 每秒发送一条固定的标准帧消息
 */
void CAN_Test(void)
{
    CAN_Init();
    uint8_t can_data[8] = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08};

    while (1)
    {
        /* 发送标准帧ID=0x02 */
        CAN_Send(0x02, 0, can_data);
        HAL_Delay(1000);
    }
}
