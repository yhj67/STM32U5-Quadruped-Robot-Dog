# STM32U5 智能四足机器狗

语音交互 × 四舵机协同 × 嵌入式控制

基于 STM32U575RIT6 的四足机器狗：离线语音识别模块识别中文指令，通过串口传给 STM32，再由 TIM PWM 驱动 4 路 SG90 舵机执行动作。

> 课程团队项目（2026-09-24，3 天完成）。团队：第 4 组 · 老吴
> 成员：冯源（项目统筹 / 答辩主讲）、张明阳（硬件连线 / 舵机调试）、杨浩杰（软件开发 / 串口通信）、舒民军（测试 / 文档整理）

## 能做什么

- 7 个可演示动作：站立、坐下、趴下、前进、握手、抖动等
- 8 条语音命令（ASRPRO 离线识别，USART3，115200 8N1）：

| 语音命令 | 动作 |
|---|---|
| 站立 | `Dog_Stand()`，四舵机 90° |
| 坐下 | `Dog_Sit()` |
| 趴下 | `Dog_Down()`，前腿 0°、后腿 180° |
| 前进 | `Dog_Step_Forward()`，对角腿 1/3 与 2/4 交替摆动，循环 5 次 |
| 握手 | `Dog_ju()` |
| 抖动 | `Dog_Shake()`，40°/140° 往复 5 次 |
| 开灯 / 关灯 | PA15 高 / 低电平（当前接的是蜂鸣器，并非真实照明灯） |

## 硬件

| 部件 | 说明 |
|---|---|
| 主控 | STM32U575RIT6，Cortex-M33 @ 160 MHz，2 MB Flash / 786 KB SRAM |
| 舵机 | SG90 × 4，180°，PWM 50 Hz 驱动 |
| 语音模块 | ASRPRO v2.0，离线识别，串口输出识别结果，自定义 8 条命令词 |
| 调试串口 | USART1（PA9/PA10），115200 8N1 |
| 语音串口 | USART3（PA5/PA7），115200 8N1 |
| 按键 | PA1 五向按键（EXTI 上升沿）、PA12 USER 按键（EXTI 下降沿），软件消抖 |
| 蜂鸣器 | PA15，GPIO 推挽输出 |

### 引脚 / 外设

| 功能 | 引脚 / 外设 |
|---|---|
| 舵机 1、3 | TIM3_CH1/CH2：PC6/PC7 |
| 舵机 2、4 | TIM15_CH1/CH2：PB14/PB15 |
| 电脑调试串口 | USART1：PA9/PA10 |
| 语音模块串口 | USART3：PA5/PA7 |

### PWM 与舵机角度

20 ms 周期（50 Hz）：0.5 ms 对应 0°，1.5 ms 对应 90°（站立中位），2.5 ms 对应 180°。

定时器：时钟 160 MHz，Prescaler 160-1 → 计数频率 1 MHz，Period 20000 → 周期 20 ms，Compare 500~2500 → 脉宽 0.5~2.5 ms。

2、4 号舵机反向安装，代码中用 `180 - Angle` 做镜像，保证四条腿动作方向一致。

```c
// Servo.c
__HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_1, Angle / 180 * 2000 + 500);
```

## 软件结构

```
dog1.ioc              STM32CubeMX 6.8.1 工程配置
Core/Src/main.c       主循环：串口 IDLE 收帧 + strcmp 命令分发 + Dog_* 动作
Core/Src/Servo.c      舵机 PWM 角度控制
Core/Inc/PetAction.*  扩展动作库：直立、摇尾、跳跃、打招呼、伸懒腰、左右转等
Core/Src/tim.c        TIM3 / TIM15 PWM 初始化
Core/Src/usart.c      USART1 / USART3 初始化
MDK-ARM/dog1.uvprojx Keil MDK-ARM V5.32 工程
```

主流程：语音输入 → ASRPRO 识别 → USART3 传输 → STM32 解析（`strcmp`）→ PWM 输出 → 舵机动作，蜂鸣器同步提示。

串口接收用中断 + IDLE 空闲中断收帧，`HAL_UART_RxCpltCallback` / `HAL_UART_AbortReceiveCpltCallback` 处理 USART1（调试）与 USART3（语音）。

## 编译与运行

1. 安装 STM32CubeMX 6.8.1、STM32Cube FW_U5 V1.2.0、Keil MDK-ARM V5.32。
2. 用 Keil 打开 `MDK-ARM/dog1.uvprojx`，编译、通过 ST-Link 下载到 STM32U575 开发板。
3. 接好 4 路 SG90 舵机与 ASRPRO 语音模块（见上表引脚），上电后先单独测试每个舵机，避免硬掰舵机摇臂。
4. 对语音模块说“站立”“前进”等命令，或用电脑串口助手（USART1，115200）查看调试输出。

实测：0 个编译错误，30.31 KB ROM / 4.14 KB RAM，7/7 动作通过，8 条语音命令可匹配。

## 已知不足（实测复盘，如实记录）

1. 阻塞式动作执行：`HAL_Delay()` 期间无法响应新语音命令，动作不能被打断。
2. 高级动作库未集成：`PetAction.c` 中的左右转、摇尾等动作尚未加入 Keil 工程编译。
3. 61 个编译警告：中文源码编码不统一、未显式包含 `string.h`、指针类型转换。本仓库已将 `main.c` 统一为 UTF-8，警告仍待消除。
4. 无姿态反馈：没有 IMU，动作是开环的，不能自动保持平衡。
5. 通信协议简单：直接 `strcmp` 字符串，无帧头、无校验、无命令 ID。
6. 供电与线束：舵机与 MCU 共用电源，线束较多，接触可靠性有风险。

后续方向：非阻塞状态机调度、MPU6050 姿态闭环、统一通信协议（帧头 + 校验）、舵机独立供电、总线舵机。

## License

本项目自有代码采用 MIT License（见 `LICENSE`）。STM32 HAL 库文件仍遵循 STMicroelectronics 的原许可。
