/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "icache.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include  "stdio.h"
#include "Servo.h"
#include "PetAction.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

uint8_t RxBuff [1];// 定义一个字符变量 (数组) 用来存放串口收到的
uint8_t DataBuff [1024];//DataBuff 数组中存放的字符的个数
uint8_t DataNum;// 定义一个字符数组 存放串口每次收到的字符串

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

#define RX_BUF_LEN 1024

//USART1 (电脑调试串口)
uint8_t RxBuff [1];
uint8_t DataBuff [RX_BUF_LEN];
uint8_t DataNum = 0;

//USART3 (LD3320 语音模块)
uint8_t RxBuff3 [1];
uint8_t DataBuff3 [RX_BUF_LEN];
uint8_t DataNum3 = 0;

/***关闭标准库下的半主机模式，以实现用自己重写的函数替换标准库中的函数****/
__ASM (".global __use_no_semihosting"); // AC6 编译器

// 标准库需要的支持函数
struct FILE {
int hadle;
};

FILE __stdout;

// 定义 _sys_exit () 以避免使用半主机模式
void _sys_exit (int x){
x = x;
}

void _ttywrch(int ch){
ch = ch;
}

// 重写 fputc 函数 实现 printf 重定向，输出到 huart1
int fputc (int ch,FILE* f){
uint8_t temp [1] = {ch};
HAL_UART_Transmit (&huart1,temp,1,2);
return ch;
}

uint8_t rn[] = "\r\n";

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

// 收到 1 字节回调
void HAL_UART_RxCpltCallback (UART_HandleTypeDef *huart)
{
if (huart->Instance == USART1)
{
DataBuff [DataNum++] = RxBuff [0];
HAL_UART_Receive_IT (&huart1,RxBuff,1);
}
else if (huart->Instance == USART3) // 新增：LD3320 语音串口
{
DataBuff3 [DataNum3++] = RxBuff3 [0];
HAL_UART_Receive_IT (&huart3,RxBuff3,1);
}
}

// 空闲中断触发 AbortReceive 后的回调：一帧接收完成
void HAL_UART_AbortReceiveCpltCallback (UART_HandleTypeDef *huart)
{
if (huart->Instance == USART1)
{
DataBuff [DataNum] = '\0';  // 补字符串结束符
DataNum = 0;
HAL_UART_Receive_IT (&huart1,RxBuff,1);
}
else if (huart->Instance == USART3) // 语音模块接收完成
{
DataBuff3 [DataNum3] = '\0';
//========【在这里插入调试打印代码】========
printf ("【语音原始数据】->% s<-\r\n",DataBuff3);
//========================================
DataNum3 = 0;
HAL_UART_Receive_IT (&huart3,RxBuff3,1);

}

}

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
uint8_t beep_flag = 0;   // 蜂鸣器开关标志：1 = 响，0 = 不响
uint8_t act_index = 0;   // 动作序号
uint8_t key_flag = 0;   // 按键按下标志

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void SystemPower_Config(void);
/* USER CODE BEGIN PFP */
// 定义函数   蜂鸣器响 n 次
void beep (int n){
for (int i=0;i<n;i++){
HAL_GPIO_WritePin (GPIOA,GPIO_PIN_15,GPIO_PIN_SET);
HAL_Delay (200);
HAL_GPIO_WritePin (GPIOA,GPIO_PIN_15,GPIO_PIN_RESET);
HAL_Delay (200);
}
}

void Dog_Stand(void);
void Dog_Down(void);
void Dog_Step_Forward(void);
void Dog_Shake(void);
void Dog_Step_Back(void);
void Dog_Sit(void);
void Dog_ju(void);

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

void HAL_GPIO_EXTI_Rising_Callback (uint16_t GPIO_Pin){//PA1
if (GPIO_PIN_1 == GPIO_Pin){
HAL_Delay (10);// 消抖
if (HAL_GPIO_ReadPin (GPIOA,GPIO_PIN_1) == GPIO_PIN_SET){
//HAL_GPIO_WritePin (GPIOA,GPIO_PIN_15,GPIO_PIN_SET);
key_flag = 1; // 仅仅置标志，不做动作
}
}
}

void HAL_GPIO_EXTI_Falling_Callback (uint16_t GPIO_Pin){//PA12
if (GPIO_PIN_12 == GPIO_Pin){
HAL_Delay (10);// 消抖
if (HAL_GPIO_ReadPin (GPIOA,GPIO_PIN_12) == GPIO_PIN_RESET){// 如果 user 按键按下
HAL_GPIO_WritePin (GPIOA,GPIO_PIN_15,GPIO_PIN_RESET);// 蜂鸣器响
}
}
}

/* USER CODE END 0 */

/**

- @brief  The application entry point.
- @retval int
*/
int main(void)
{
/* USER CODE BEGIN 1 */

/* USER CODE END 1 */

/* MCU Configuration--------------------------------------------------------*/

/* Reset of all peripherals, Initializes the Flash interface and the Systick. */
HAL_Init();

/* USER CODE BEGIN Init */

/* USER CODE END Init */

/* Configure the system clock */
SystemClock_Config();

/* Configure the System Power */
SystemPower_Config();

/* USER CODE BEGIN SysInit */

/* USER CODE END SysInit */

/* Initialize all configured peripherals */
MX_GPIO_Init();
MX_ICACHE_Init();
MX_USART1_UART_Init();
MX_TIM3_Init();
MX_TIM15_Init();
MX_USART3_UART_Init();
/* USER CODE BEGIN 2 */

printf("Ready Receive !\r\n");

//========USART1 电脑调试串口 ========
HAL_UART_Receive_IT (&huart1,RxBuff,1);
__HAL_UART_CLEAR_IDLEFLAG (&huart1);
__HAL_UART_ENABLE_IT (&huart1,UART_IT_IDLE);

//======== 新增 USART3 LD3320 语音模块 ！！========
HAL_UART_Receive_IT (&huart3,RxBuff3,1);
__HAL_UART_CLEAR_IDLEFLAG (&huart3);
__HAL_UART_ENABLE_IT (&huart3,UART_IT_IDLE);

Servo_Init ();	// 舵机初始化函数，初始化 PWM 输出，驱动机器狗舵机
Dog_Stand ();

/* USER CODE END 2 */

/* Infinite loop */
/* USER CODE BEGIN WHILE */
int xiangme=0;
int n;
char buff[256];

while (1)
{

//===== 天问 ASRPRO 语音模块【中文指令】判断 DataBuff3=====
if (strcmp ("站立",DataBuff3)==0 || strcmp ("站立 \r",DataBuff3)==0 || strcmp ("站立 \r\n",DataBuff3)==0){
Dog_Stand ();
printf ("语音指令：站立 \r\n");
memset (DataBuff3,0,sizeof (DataBuff3));
}
else if (strcmp ("坐下",DataBuff3)==0 || strcmp ("坐下 \r",DataBuff3)==0 || strcmp ("坐下 \r\n",DataBuff3)==0){
Dog_Sit ();
printf ("语音指令：坐下 \r\n");
memset (DataBuff3,0,sizeof (DataBuff3));
}
else if (strcmp ("趴下",DataBuff3)==0 || strcmp ("趴下 \r",DataBuff3)==0 || strcmp ("趴下 \r\n",DataBuff3)==0){
Dog_Down ();
printf ("语音指令：趴下 \r\n");
memset (DataBuff3,0,sizeof (DataBuff3));
}
else if (strcmp ("前进",DataBuff3)==0 || strcmp ("前进 \r",DataBuff3)==0 || strcmp ("前进 \r\n",DataBuff3)==0){
Dog_Step_Forward ();
printf ("语音指令：前进 \r\n");
memset (DataBuff3,0,sizeof (DataBuff3));
}
else if (strcmp ("握手",DataBuff3)==0 || strcmp ("握手 \r",DataBuff3)==0 || strcmp ("握手 \r\n",DataBuff3)==0){
Dog_ju ();
printf ("语音指令：握手 \r\n");
memset (DataBuff3,0,sizeof (DataBuff3));
}
else if (strcmp ("抖动",DataBuff3)==0 || strcmp ("抖动 \r",DataBuff3)==0 || strcmp ("抖动 \r\n",DataBuff3)==0){
Dog_Shake ();
printf ("语音指令：抖动 \r\n");
memset (DataBuff3,0,sizeof (DataBuff3));
}
else if (strcmp ("开灯",DataBuff3)==0 || strcmp ("开灯 \r",DataBuff3)==0 || strcmp ("开灯 \r\n",DataBuff3)==0){
HAL_GPIO_WritePin (GPIOA,GPIO_PIN_15,GPIO_PIN_SET);

printf ("语音指令：蜂鸣器开 \r\n");
memset (DataBuff3,0,sizeof (DataBuff3));
}
else if (strcmp ("关灯",DataBuff3)==0 || strcmp ("关灯 \r",DataBuff3)==0 || strcmp ("关灯 \r\n",DataBuff3)==0){
HAL_GPIO_WritePin (GPIOA,GPIO_PIN_15,GPIO_PIN_RESET);
printf ("语音指令：蜂鸣器关 \r\n");
memset (DataBuff3,0,sizeof (DataBuff3));
}

/* USER CODE END WHILE */

/* USER CODE BEGIN 3 */

/* USER CODE END WHILE */

/* USER CODE BEGIN 3 */

}
/* USER CODE END 3 */
}

/**

- @brief System Clock Configuration
- @retval None
*/
void SystemClock_Config(void)
{
RCC_OscInitTypeDef RCC_OscInitStruct = {0};
RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

/** Configure the main internal regulator output voltage
*/
if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
{
Error_Handler();
}

/** Initializes the CPU, AHB and APB buses clocks
*/
RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_MSI;
RCC_OscInitStruct.MSIState = RCC_MSI_ON;
RCC_OscInitStruct.MSICalibrationValue = RCC_MSICALIBRATION_DEFAULT;
RCC_OscInitStruct.MSIClockRange = RCC_MSIRANGE_0;
RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_MSI;
RCC_OscInitStruct.PLL.PLLMBOOST = RCC_PLLMBOOST_DIV4;
RCC_OscInitStruct.PLL.PLLM = 3;
RCC_OscInitStruct.PLL.PLLN = 10;
RCC_OscInitStruct.PLL.PLLP = 2;
RCC_OscInitStruct.PLL.PLLQ = 2;
RCC_OscInitStruct.PLL.PLLR = 1;
RCC_OscInitStruct.PLL.PLLRGE = RCC_PLLVCIRANGE_1;
RCC_OscInitStruct.PLL.PLLFRACN = 0;
if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
{
Error_Handler();
}

/** Initializes the CPU, AHB and APB buses clocks
*/
RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
|RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2
|RCC_CLOCKTYPE_PCLK3;
RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
RCC_ClkInitStruct.APB3CLKDivider = RCC_HCLK_DIV1;

if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
{
Error_Handler();
}
}

/**

- @brief Power Configuration
- @retval None
*/
static void SystemPower_Config(void)
{

/*

- Disable the internal Pull-Up in Dead Battery pins of UCPD peripheral
*/
HAL_PWREx_DisableUCPDDeadBattery();
/* USER CODE BEGIN PWR */
/* USER CODE END PWR */
}

/* USER CODE BEGIN 4 */
#include "PetAction.h"
#include "Servo.h"
#include "gpio.h"

/**

- @brief  全部舵机归中，站立姿态 (90 度)
*/
void Dog_Stand (void)
{
Servo_Angle1 (90);
Servo_Angle2 (90);
Servo_Angle3 (90);
Servo_Angle4 (90);
HAL_Delay (300);
}

/**

- @brief 趴下姿态
*/
void Dog_Down (void)
{
Servo_Angle1 (0);
Servo_Angle2 (0);
Servo_Angle3 (180);
Servo_Angle4 (180);
HAL_Delay (400);
}

/**

- @brief 机器狗向前迈步，单步动作
*/
void Dog_Step_Forward (void)
{

// 初始站立中位
Servo_Angle1 (90);
Servo_Angle2 (90);
Servo_Angle3 (90);
Servo_Angle4 (90);
HAL_Delay (300);

for (uint8_t i = 0; i < 5; i++)
{
//===== 第一组：右前 (1)+ 右后 (3) 向后摆，向后划地，推动机身向前 =====
Servo_Angle1 (125);
Servo_Angle3 (125);
HAL_Delay (280);

// 回到中位
Servo_Angle1 (90);//1
Servo_Angle3 (90);//2
HAL_Delay (220);

//===== 第二组：左前 (2)+ 左后 (4) 向后摆，继续推机身向前 =====
Servo_Angle2 (125);
Servo_Angle4 (125);
HAL_Delay (280);

// 回到中位，完成一整步
Servo_Angle2 (90);//4
Servo_Angle4 (90);//3
HAL_Delay (220);
}

// 走完 5 步，全部回到站立中位
Servo_Angle1 (90);
Servo_Angle2 (90);
Servo_Angle3 (90);
Servo_Angle4 (90);
HAL_Delay (300);

}

/**

- @brief doudong
*/
void Dog_Shake (void)
{
for (uint8_t i=0;i<5;i++)
{
Servo_Angle1 (40);
Servo_Angle2 (140);
HAL_Delay (250);
Servo_Angle1 (140);
Servo_Angle2 (40);
HAL_Delay (250);
}
Dog_Stand ();
}

/**

- @brief 向后退单步
*/
void Dog_Step_Back (void)
{
for (int n=0;n<10;n++)
{
Servo_Angle1 (130);//1
Servo_Angle2 (50);//4
Servo_Angle3 (130);//2
Servo_Angle4 (50);//3
HAL_Delay (350);
Servo_Angle1(50);
Servo_Angle2(130);
Servo_Angle3(50);
Servo_Angle4(130);
HAL_Delay(350);

}
}

void Dog_Sit(void)
{
Servo_Angle1(90);
Servo_Angle3(90);
Servo_Angle2(0);//4
Servo_Angle4(180);
HAL_Delay(450);
}

void Dog_ju(void)
{
Servo_Angle1(90);//1
for(int i=0;i<6;i++)
{
Servo_Angle3(0);//2
HAL_Delay(100);
Servo_Angle3(100);
HAL_Delay(100);
}

Servo_Angle2(90);//4
Servo_Angle4(90);//3
HAL_Delay(450);

}

/* USER CODE END 4 */

/**

- @brief  This function is executed in case of error occurrence.
- @retval None
*/
void Error_Handler(void)
{
/* USER CODE BEGIN Error_Handler_Debug */
/* User can add his own implementation to report the HAL error return state */
__disable_irq();
while (1)
{
}
/* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**

- @brief  Reports the name of the source file and the source line number
- where the assert_param error has occurred.
- @param  file: pointer to the source file name
- @param  line: assert_param error line source number
- @retval None
*/
void assert_failed(uint8_t *file, uint32_t line)
{
/* USER CODE BEGIN 6 */
/* User can add his own implementation to report the file name and line number,
ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
/* USER CODE END 6 */
}

#endif /* USE_FULL_ASSERT */