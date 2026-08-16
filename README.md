# xinhuo 🔥 — STM32 嵌入式学习项目合集

> 从零开始的 STM32 学习笔记：11 个递进式实验，覆盖 GPIO、外部中断、串口、定时器、PWM、ADC、OLED 显示、CAN 总线、ESP8266 通信与 FreeRTOS 多任务。

## 项目简介

本仓库是我学习 STM32 过程中的实验代码合集，按学习顺序编号（01 → 10 + FreeRTOS）。每个实验都是独立完整的 Keil MDK 工程，可直接编译烧录。

- **主控芯片**：STM32F103RCT6（Cortex-M3）
- **开发工具**：Keil MDK5 + STM32CubeMX（HAL 库）；`01流水灯` 为标准外设库工程
- **调试器**：J-Link / ST-Link

## 硬件要求

- STM32F103RCT6 核心板（板载 8 个 LED，接 PC0-PC7）
- 以下外设模块按实验需要：
  - ATK-1218 GPS 模块（04）
  - DHT11 温湿度传感器（05、06）
  - 4 位数码管（06）
  - 0.96 寸 OLED 显示屏，SSD1306 驱动（08、09 复用）
  - CAN 收发器（09）
  - ESP-01（ESP8266）WiFi 模块（10）

## 实验目录

| 序号 | 文件夹 | 实验内容 |
|------|--------|----------|
| 01 | `01流水灯` | 标准外设库入门：8 个 LED 流水灯（PC0-PC7） |
| 02 | `02cubemx点灯` | CubeMX + HAL 库点灯入门工程 |
| 03 | `03中断` | EXTI 外部中断（EXTI9_5） |
| 04 | `04serial+GPS_ATK1218` | USART 串口通信 + ATK-1218 GPS 模块数据解析 |
| 05 | `05定时器+PWM+DHT11` | TIM3 定时器 + PWM 输出 + DHT11 温湿度采集 |
| 06 | `06数码管` | DHT11 温湿度数据实时显示在数码管上 |
| 07 | `07ADC` | ADC1 多通道电压采集（自动校准，串口打印） |
| 08 | `08OLED` | SSD1306 OLED 显示驱动（字符显示与测试） |
| 09 | `09CAN` | CAN 总线通信（波特率配置 + 收发测试） |
| 10 | `10ESP01` | ESP-01（ESP8266）AT 指令通信测试 |
| —  | `FreeRTOS` | FreeRTOS 多任务实验：任务创建、队列、信号量、互斥锁、任务通知、事件组、软件定时器 |

## 快速开始

1. 安装 [Keil MDK5](https://www.keil.com/download/product/) 与 [STM32CubeMX](https://www.st.com/en/development-tools/stm32cubemx.html)
2. 打开对应实验目录下的 `MDK-ARM/*.uvprojx` 工程文件（例如 `05定时器+PWM+DHT11/04.Timer/MDK-ARM/04.Timer.uvprojx`）
3. 连接调试器与开发板，编译下载即可运行

> 提示：`01流水灯` 为标准外设库工程，打开 `01流水灯/project.uvprojx`；`03中断`、`04serial+GPS_ATK1218` 的工程在各自 `project/MDK-ARM/` 目录下。

## 目录结构说明

```
xinhuo/
├── 01流水灯/            # Keil 标准外设库工程（Library/Start/User）
├── 02cubemx点灯/        # CubeMX 生成工程（Core/Drivers）
├── 03中断/
├── ...
├── FreeRTOS/01Task/     # CubeMX + FreeRTOS 工程（Middlewares/FreeRTOS）
├── LICENSE              # MIT 许可证
└── README.md
```

CubeMX 工程重新生成时选择 `MDK-ARM` 工具链即可（各工程已附带 `.ioc` 配置文件和完整 HAL 驱动，无需额外生成）。

## 许可证

[MIT](LICENSE) © Planck-Macos
