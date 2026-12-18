# RM_catch_car

基于 **STM32F405RGT6** 的 RoboMaster 抓取机器人控制程序：通过 DJI **DR16** 接收机读取遥控器数据，使用 **DRV8833** 双 H 桥驱动多路直流电机实现全向移动与升降，并用两路舵机完成机械臂俯仰与夹爪开合。

## 功能特性

- **DR16 遥控解析**：USART3（100000 bps，偶校验）+ DMA 接收 18 字节遥控器数据帧，解析 4 路摇杆通道、2 路拨杆与键鼠数据
- **全向底盘控制**：4 路电机（左前 / 左后 / 右前 / 右后）+ 麦轮布局，支持前进、后退、左右平移、左右转向与刹车
- **升降机构**：1 路电机驱动上下运动（两档速度）
- **机械臂与夹爪**：MG996R 舵机实现机械臂俯仰角度连续调节与夹爪张合

## 硬件平台

| 项目 | 型号 / 规格 |
| --- | --- |
| 主控 | STM32F405RGT6（LQFP64，HSE 8 MHz，PLL 168 MHz） |
| 遥控接收 | DJI DR16 接收机（USART3，100000 bps，偶校验，18 字节帧） |
| 电机驱动 | DRV8833 双 H 桥 × 3（5 路电机通道） |
| 舵机 | MG996R × 2（机械臂俯仰、夹爪） |
| 调试接口 | SWD（PA13 / PA14） |

## 引脚分配

### 电机 PWM（DRV8833）

| 电机通道 | 驱动引脚 | 定时器通道 | MCU 引脚 |
| --- | --- | --- | --- |
| 左前 LF | IN1 / IN2 | TIM2_CH2 / TIM2_CH3 | PA1 / PB10 |
| 左后 LH | IN1 / IN2 | TIM3_CH1 / TIM3_CH2 | PA6 / PA7 |
| 右前 RF | IN1 / IN2 | TIM3_CH3 / TIM3_CH4 | PB0 / PB1 |
| 右后 RH | IN1 / IN2 | TIM4_CH1 / TIM4_CH2 | PB6 / PB7 |
| 升降 UD | IN1 / IN2 | TIM4_CH3 / TIM4_CH4 | PB8 / PB9 |

- TIM2 / TIM3 / TIM4：PSC = 84-1，ARR = 100-1，PWM 频率 10 kHz，占空比 0~100 对应速度 0~100
- 默认使用慢衰减模式（可通过 `DRV8833_SetDecayMode()` 切换）

### 舵机与通信

| 功能 | 定时器 / 外设 | MCU 引脚 | 参数 |
| --- | --- | --- | --- |
| 夹爪舵机 | TIM8_CH1 | PC6 | PSC = 168-1，ARR = 20000-1，50 Hz（1 µs/tick） |
| 机械臂俯仰舵机 | TIM5_CH3 | PA2 | PSC = 84-1，ARR = 20000-1，50 Hz（1 µs/tick） |
| DR16 接收机 | USART3_RX（DMA） | PB11 | 100000 bps，偶校验，仅接收 |

## 遥控器控制说明

| 条件 | 动作 | 说明 |
| --- | --- | --- |
| s2 = 1，ch3 > 1124 | `Forward` 前进 | 速度 30 |
| s2 = 1，ch3 < 924 | `Backward` 后退 | 速度 30 |
| s2 = 1，ch2 > 1124 | `Move_Left` 左平移 | 速度 30 |
| s2 = 1，ch2 < 924 | `Move_Right` 右平移 | 速度 30 |
| s2 = 1，ch0 > 1124 | `Turn_Right` 右转 | 速度 20 |
| s2 = 1，ch0 < 924 | `Turn_Left` 左转 | 速度 20 |
| s2 = 1，ch3 在 924~1124 | `Brake` 刹车 | 摇杆回中 |
| s2 = 3，ch3 > 1124 | `Move_UP(60)` 升降快速上升 | |
| s2 = 3，ch3 在 924~1000 | `Move_UP(20)` 升降慢速上升 | |
| s2 = 3，ch3 < 924 | `UD_Brake` 升降刹车 | |
| s2 = 3，ch1 > 1024 | 机械臂俯仰减小 | 比较值在 500~2500 间连续变化 |
| s2 = 3，ch1 < 1024 | 机械臂俯仰增大 | 比较值在 500~2500 间连续变化 |
| s2 = 3，s1 = 1 | `Loosen` 夹爪松开 | TIM8_CH1 = 2500 |
| s2 = 3，s1 = 3 | `Grasp` 夹爪夹紧 | TIM8_CH1 = 1820 |

> 拨杆值：1 = 上位，3 = 中位，2 = 下位（与 RoboMaster SDK 定义一致）。

## 目录结构

```
catch_car/
└── dr16/
    ├── Core/
    │   ├── Inc/                  # 头文件（drv8833.h、steering_engine.h 等）
    │   └── Src/
    │       ├── main.c            # 主循环、DR16 解析与遥控逻辑
    │       ├── drv8833.c         # DRV8833 电机驱动与底盘运动封装
    │       ├── steering_engine.c # 舵机初始化、夹爪开合
    │       ├── 遥控器.cpp        # DR16 解析参考例程（未参与工程编译）
    │       └── tim.c / usart.c / dma.c / gpio.c ...  # CubeMX 生成的外设初始化
    ├── Drivers/                  # STM32F4 HAL 库与 CMSIS
    ├── cmake/                    # 交叉编译工具链与 CubeMX 生成脚本
    ├── CMakeLists.txt            # 工程构建脚本
    ├── CMakePresets.json         # 构建预设（Debug / Release 等）
    └── dr16.ioc                  # STM32CubeMX 工程文件
```

## 编译与烧录

### 环境要求

- [STM32CubeCLT](https://www.st.com/en/development-tools/stm32cubeclt.html)（含 `arm-none-eabi-gcc`、CMake、Ninja）或 STM32CubeIDE / 独立安装的 CMake + Ninja + ARM GCC 工具链
- 烧录工具：ST-Link 或 STM32CubeProgrammer

### 编译

在 `dr16` 目录下执行：

```bash
cmake --preset Debug
cmake --build --preset Debug
```

生成的固件位于 `dr16/build/Debug/dr16.elf`。发布版可将 `Debug` 替换为 `Release`。

### 烧录

```bash
STM32_Programmer_CLI -c port=SWD -w build/Debug/dr16.elf -v -rst
```

也可在 STM32CubeIDE 中打开工程直接下载调试。

## 说明

- 工程由 STM32CubeMX 生成（HAL 库 FW_F4 V1.28.2，CMake 工具链），外设配置可通过 `dr16/dr16.ioc` 修改后重新生成。
- `Core/Src/遥控器.cpp` 为早期参考代码，未加入 CMake 构建列表，不参与编译。
- 舵机比较值 500~2500 对应 0.5 ms~2.5 ms 脉宽，上电初始值 2500，注意机械结构限位以免舵机堵转。