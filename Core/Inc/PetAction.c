#include "PetAction.h"  // 包含宠物动作控制相关的头文件
#include "Servo.h"      // 包含舵机控制相关的头文件

/*舵机位置
    1        2

    

    
    3        4
*/
	
// 舵机充当腿，括号里的值为0时表示的是腿向前进的方向甩，90度是站立

#define Chongfunumber 5  // 定义动作重复次数常量，默认值为5次

uint16_t PAnumbers=Chongfunumber;  // 当前动作重复次数计数器，初始化为默认重复次数
uint16_t TiaoTurn=0;               // 跳跃动作交替标志1，用于控制跳跃动作的交替执行
uint16_t TiaoTurn2=0;              // 跳跃动作交替标志2，用于控制另一种跳跃动作的交替执行
uint8_t WeiBa=0;                   // 尾巴动作标志，控制是否执行摇尾巴动作
uint16_t Action_Mode=0;            // 当前动作模式标识，用于确定执行哪种动作
uint16_t SpeedDelay=200;           // 动作速度延迟时间(毫秒)，控制动作执行速度
uint16_t SwingDelay=6;             // 摇摆动作延迟时间(毫秒)，控制摇摆动作的速度
uint16_t Face_Mode=0;              // 面部模式标识，用于控制面部表情(未在代码中使用)
uint16_t Sustainedmove=0;          // 持续运动标志，控制是否持续执行当前动作

// 放松趴下动作函数
void Action_relaxed_getdowm(void)
{
	Servo_Angle1(20);  // 设置舵机1角度为20度(前腿向下)
	Servo_Angle2(20);  // 设置舵机2角度为20度(前腿向下)
	HAL_Delay(80);     // 延迟80毫秒，等待舵机到位
	Servo_Angle3(160); // 设置舵机3角度为160度(后腿向上)
	Servo_Angle4(160); // 设置舵机4角度为160度(后腿向上)
}

// 站立动作函数
void Action_upright(void)
{
	Servo_Angle1(90);  // 设置舵机1角度为90度(前腿站立)
	Servo_Angle2(90);  // 设置舵机2角度为90度(前腿站立)
	HAL_Delay(80);     // 延迟80毫秒，等待舵机到位
	Servo_Angle3(90);  // 设置舵机3角度为90度(后腿站立)
	Servo_Angle4(90);  // 设置舵机4角度为90度(后腿站立)
	
	if(WeiBa==1)       // 检查尾巴动作标志是否启用
	{
		Action_Mode=9; // 如果启用，切换到摇尾巴模式(模式9)
	}
}

// 另一种站立动作函数(先设置后腿)
void Action_upright2(void)
{
	Servo_Angle3(90);  // 设置舵机3角度为90度(后腿站立)
	Servo_Angle4(90);  // 设置舵机4角度为90度(后腿站立)
	HAL_Delay(80);     // 延迟80毫秒，等待舵机到位
	Servo_Angle1(90);  // 设置舵机1角度为90度(前腿站立)
	Servo_Angle2(90);  // 设置舵机2角度为90度(前腿站立)
	
	if(WeiBa==1)       // 检查尾巴动作标志是否启用
	{
		Action_Mode=9; // 如果启用，切换到摇尾巴模式(模式9)
	}
}

// 完全趴下动作函数
void Action_getdowm(void)
{
	Servo_Angle1(20);  // 设置舵机1角度为20度(前腿向下)
	Servo_Angle2(20);  // 设置舵机2角度为20度(前腿向下)
	HAL_Delay(80);     // 延迟80毫秒，等待舵机到位
	Servo_Angle3(20);  // 设置舵机3角度为20度(后腿向下)
	Servo_Angle4(20);  // 设置舵机4角度为20度(后腿向下)
	
	if(WeiBa==1)       // 检查尾巴动作标志是否启用
	{
		Action_Mode=9; // 如果启用，切换到摇尾巴模式(模式9)
	}
}

// 坐下动作函数
void Action_sit(void)
{
	Servo_Angle1(90);  // 设置舵机1角度为90度(前腿站立)
	Servo_Angle2(90);  // 设置舵机2角度为90度(前腿站立)
	HAL_Delay(80);     // 延迟80毫秒，等待舵机到位
	Servo_Angle3(20);  // 设置舵机3角度为20度(后腿向下)
	Servo_Angle4(20);  // 设置舵机4角度为20度(后腿向下)
	
	if(WeiBa==1)       // 检查尾巴动作标志是否启用
	{
		Action_Mode=9; // 如果启用，切换到摇尾巴模式(模式9)
	}
}

// 前进动作函数
void Action_advance(void)
{
	Action_Mode =4;  // 设置当前动作为前进模式(模式4)
	while(Action_Mode==4)  // 循环执行，直到动作模式改变
	{
		PAnumbers=Chongfunumber;  // 重置动作重复次数计数器
		while((PAnumbers || Sustainedmove)&& Action_Mode==4)  // 循环执行指定次数或持续运动
		{
			Servo_Angle2(45);	  // 设置舵机2角度为45度(前腿2向前)
			Servo_Angle3(45);     // 设置舵机3角度为45度(后腿3向前)
			HAL_Delay(SpeedDelay); // 延迟指定时间
			if(Action_Mode!=4)break;  // 检查动作模式是否改变，如果改变则跳出循环
			Servo_Angle1(135);	  // 设置舵机1角度为135度(前腿1向后)
			Servo_Angle4(135);    // 设置舵机4角度为135度(后腿4向后)
			HAL_Delay(SpeedDelay); // 延迟指定时间
			if(Action_Mode!=4)break;  // 检查动作模式是否改变
			Servo_Angle2(90);	  // 设置舵机2角度为90度(前腿2回中)
			Servo_Angle3(90);     // 设置舵机3角度为90度(后腿3回中)
			HAL_Delay(SpeedDelay); // 延迟指定时间
			if(Action_Mode!=4)break;  // 检查动作模式是否改变
			Servo_Angle1(90);	  // 设置舵机1角度为90度(前腿1回中)
			Servo_Angle4(90);     // 设置舵机4角度为90度(后腿4回中)
			HAL_Delay(SpeedDelay); // 延迟指定时间
			if(Action_Mode!=4)break;  // 检查动作模式是否改变
	
			Servo_Angle1(45);	  // 设置舵机1角度为45度(前腿1向前)
			Servo_Angle4(45);     // 设置舵机4角度为45度(后腿4向前)
			HAL_Delay(SpeedDelay); // 延迟指定时间
			if(Action_Mode!=4)break;  // 检查动作模式是否改变
			Servo_Angle2(135);	  // 设置舵机2角度为135度(前腿2向后)
			Servo_Angle3(135);    // 设置舵机3角度为135度(后腿3向后)
			HAL_Delay(SpeedDelay); // 延迟指定时间
			if(Action_Mode!=4)break;  // 检查动作模式是否改变
			Servo_Angle1(90);	  // 设置舵机1角度为90度(前腿1回中)
			Servo_Angle4(90);     // 设置舵机4角度为90度(后腿4回中)
			HAL_Delay(SpeedDelay); // 延迟指定时间
			if(Action_Mode!=4)break;  // 检查动作模式是否改变
			Servo_Angle2(90);	  // 设置舵机2角度为90度(前腿2回中)
			Servo_Angle3(90);     // 设置舵机3角度为90度(后腿3回中)
			HAL_Delay(SpeedDelay); // 延迟指定时间
			if(Action_Mode!=4)break;  // 检查动作模式是否改变
			
			PAnumbers--;  // 减少重复次数计数器
		}
		if(Sustainedmove!=1 && Action_Mode==4)  // 如果不是持续运动模式且仍在前进模式
			Action_Mode=2;  // 切换到模式2(可能是默认站立模式)
	}
}

// 后退动作函数
void Action_back(void)
{
	Action_Mode=5;  // 设置当前动作为后退模式(模式5)
	while(Action_Mode==5)  // 循环执行，直到动作模式改变
	{
		PAnumbers=Chongfunumber;  // 重置动作重复次数计数器
		while((PAnumbers || Sustainedmove) && Action_Mode==5 )  // 循环执行指定次数或持续运动
		{
			Servo_Angle2(135);	  // 设置舵机2角度为135度(前腿2向后)
			Servo_Angle3(135);    // 设置舵机3角度为135度(后腿3向后)
			HAL_Delay(SpeedDelay); // 延迟指定时间
			if(Action_Mode!=5)break;  // 检查动作模式是否改变
			Servo_Angle1(45);	  // 设置舵机1角度为45度(前腿1向前)
			Servo_Angle4(45);     // 设置舵机4角度为45度(后腿4向前)
			HAL_Delay(SpeedDelay); // 延迟指定时间
			if(Action_Mode!=5)break;  // 检查动作模式是否改变
			Servo_Angle2(90);	  // 设置舵机2角度为90度(前腿2回中)
			Servo_Angle3(90);     // 设置舵机3角度为90度(后腿3回中)
			HAL_Delay(SpeedDelay); // 延迟指定时间
			if(Action_Mode!=5)break;  // 检查动作模式是否改变
			Servo_Angle1(90);	  // 设置舵机1角度为90度(前腿1回中)
			Servo_Angle4(90);     // 设置舵机4角度为90度(后腿4回中)
			HAL_Delay(SpeedDelay); // 延迟指定时间
			if(Action_Mode!=5)break;  // 检查动作模式是否改变
			
			Servo_Angle1(135);	  // 设置舵机1角度为135度(前腿1向后)
			Servo_Angle4(135);    // 设置舵机4角度为135度(后腿4向后)
			HAL_Delay(SpeedDelay); // 延迟指定时间
			if(Action_Mode!=5)break;  // 检查动作模式是否改变
			Servo_Angle2(45);	  // 设置舵机2角度为45度(前腿2向前)
			Servo_Angle3(45);     // 设置舵机3角度为45度(后腿3向前)
			HAL_Delay(SpeedDelay); // 延迟指定时间
			if(Action_Mode!=5)break;  // 检查动作模式是否改变
			Servo_Angle1(90);	  // 设置舵机1角度为90度(前腿1回中)
			Servo_Angle4(90);     // 设置舵机4角度为90度(后腿4回中)
			HAL_Delay(SpeedDelay); // 延迟指定时间
			if(Action_Mode!=5)break;  // 检查动作模式是否改变
			Servo_Angle2(90);	  // 设置舵机2角度为90度(前腿2回中)
			Servo_Angle3(90);     // 设置舵机3角度为90度(后腿3回中)
			HAL_Delay(SpeedDelay); // 延迟指定时间
			if(Action_Mode!=5)break;  // 检查动作模式是否改变
			
			PAnumbers--;  // 减少重复次数计数器
		}
		if(Sustainedmove!=1 && Action_Mode==5)  // 如果不是持续运动模式且仍在后退模式
		Action_Mode=2;  // 切换到模式2(可能是默认站立模式)
	}
}

// 向左旋转动作函数
void Action_Lrotation(void)
{
	while(Action_Mode==6)  // 循环执行，直到动作模式改变
	{
		PAnumbers=Chongfunumber;  // 重置动作重复次数计数器
		PAnumbers=PAnumbers+Chongfunumber;  // 增加重复次数(旋转需要更多步骤)
		while((PAnumbers || Sustainedmove) && Action_Mode==6)  // 循环执行指定次数或持续运动
		{
			Servo_Angle2(45);     // 设置舵机2角度为45度(前腿2向前)
			Servo_Angle3(135);    // 设置舵机3角度为135度(后腿3向后)
			HAL_Delay(SpeedDelay); // 延迟指定时间
			if(Action_Mode!=6)break;  // 检查动作模式是否改变
			Servo_Angle1(45);     // 设置舵机1角度为45度(前腿1向前)
			Servo_Angle4(135);    // 设置舵机4角度为135度(后腿4向后)
			HAL_Delay(SpeedDelay); // 延迟指定时间
			if(Action_Mode!=6)break;  // 检查动作模式是否改变
			Servo_Angle2(90);     // 设置舵机2角度为90度(前腿2回中)
			Servo_Angle3(90);	  // 设置舵机3角度为90度(后腿3回中)
			HAL_Delay(SpeedDelay); // 延迟指定时间
			if(Action_Mode!=6)break;  // 检查动作模式是否改变
			Servo_Angle1(90);     // 设置舵机1角度为90度(前腿1回中)
			Servo_Angle4(90);	  // 设置舵机4角度为90度(后腿4回中)
			HAL_Delay(SpeedDelay); // 延迟指定时间
			if(Action_Mode!=6)break;  // 检查动作模式是否改变
			
			PAnumbers--;  // 减少重复次数计数器
		}
		if(Sustainedmove!=1 && Action_Mode==6)  // 如果不是持续运动模式且仍在左转模式
		Action_Mode=2;  // 切换到模式2(可能是默认站立模式)
	}
}

// 向右旋转动作函数
void Action_Rrotation(void)
{
	while(Action_Mode==7)  // 循环执行，直到动作模式改变
	{
		PAnumbers=Chongfunumber;  // 重置动作重复次数计数器
		PAnumbers=PAnumbers+Chongfunumber;  // 增加重复次数(旋转需要更多步骤)
		while((PAnumbers || Sustainedmove)  && Action_Mode==7)  // 循环执行指定次数或持续运动
		{
			Servo_Angle1(45);     // 设置舵机1角度为45度(前腿1向前)
			Servo_Angle4(135);    // 设置舵机4角度为135度(后腿4向后)
			HAL_Delay(SpeedDelay); // 延迟指定时间
			if(Action_Mode!=7)break;  // 检查动作模式是否改变
			Servo_Angle2(45);     // 设置舵机2角度为45度(前腿2向前)
			Servo_Angle3(135);    // 设置舵机3角度为135度(后腿3向后)
			HAL_Delay(SpeedDelay); // 延迟指定时间
			if(Action_Mode!=7)break;  // 检查动作模式是否改变
			Servo_Angle1(90);     // 设置舵机1角度为90度(前腿1回中)
			Servo_Angle4(90);	  // 设置舵机4角度为90度(后腿4回中)
			HAL_Delay(SpeedDelay); // 延迟指定时间
			if(Action_Mode!=7)break;  // 检查动作模式是否改变
			Servo_Angle2(90);     // 设置舵机2角度为90度(前腿2回中)
			Servo_Angle3(90);	  // 设置舵机3角度为90度(后腿3回中)
			HAL_Delay(SpeedDelay); // 延迟指定时间
			if(Action_Mode!=7)break;  // 检查动作模式是否改变
			
			PAnumbers--;  // 减少重复次数计数器
		}
		if(Sustainedmove!=1 && Action_Mode==7)  // 如果不是持续运动模式且仍在右转模式
		Action_Mode=2;  // 切换到模式2(可能是默认站立模式)
	}
}

// 摇摆身体动作函数
void Action_Swing(void)
{
	while(Action_Mode==8)  // 循环执行，直到动作模式改变
	{
		for(uint8_t i=30;i<150;i++)  // 从30度到150度循环增加角度
		{
			Servo_Angle1(i);  // 设置舵机1角度
			Servo_Angle2(i);  // 设置舵机2角度
			Servo_Angle3(i);  // 设置舵机3角度
			Servo_Angle4(i);  // 设置舵机4角度
			HAL_Delay(SwingDelay);  // 延迟指定时间
			if(Action_Mode!=8)break;  // 检查动作模式是否改变
		}
		for(uint8_t i=150;i>30;i--)  // 从150度到30度循环减少角度
		{
			Servo_Angle1(i);  // 设置舵机1角度
			Servo_Angle2(i);  // 设置舵机2角度
			Servo_Angle3(i);  // 设置舵机3角度
			Servo_Angle4(i);  // 设置舵机4角度
			HAL_Delay(SwingDelay);  // 延迟指定时间
			if(Action_Mode!=8)break;  // 检查动作模式是否改变
		}
		if(Action_Mode!=8)break;  // 检查动作模式是否改变
	}
}

// 摇尾巴动作函数
void Action_SwingTail(void)
{
	HAL_Delay(60);  // 初始延迟60毫秒
	while(Action_Mode==9)  // 循环执行，直到动作模式改变
	{
		for(uint8_t i=30;i<150;i++)  // 从30度到150度循环增加角度
		{
			WServo_Angle(i);  // 设置尾巴舵机角度
			HAL_Delay(SwingDelay);  // 延迟指定时间
			if(Action_Mode!=9)break;  // 检查动作模式是否改变
		}
		for(uint8_t i=150;i>30;i--)  // 从150度到30度循环减少角度
		{
			WServo_Angle(i);  // 设置尾巴舵机角度
			HAL_Delay(SwingDelay);  // 延迟指定时间
			if(Action_Mode!=9)break;  // 检查动作模式是否改变
		}
		if(Action_Mode!=9)break;  // 检查动作模式是否改变
	}
	HAL_Delay(100);  // 结束延迟100毫秒
}

// 向前跳跃动作函数
void Action_JumpU(void)
{
	if(TiaoTurn==0)  // 检查跳跃交替标志
	{
		Servo_Angle1(140);  // 设置舵机1角度为140度
		Servo_Angle4(35);   // 设置舵机4角度为35度
		HAL_Delay(SpeedDelay);  // 延迟指定时间
		
		Servo_Angle2(140);  // 设置舵机2角度为140度
		Servo_Angle3(35);   // 设置舵机3角度为35度
		HAL_Delay(SpeedDelay+80);  // 延迟指定时间(比正常延迟长80ms)
		
		Action_Mode=2;  // 切换到模式2(可能是默认站立模式)
		TiaoTurn=1;     // 切换跳跃交替标志
	}
	else  // 交替执行另一种跳跃动作
	{
		Servo_Angle2(140);  // 设置舵机2角度为140度
		Servo_Angle3(35);   // 设置舵机3角度为35度
		HAL_Delay(SpeedDelay);  // 延迟指定时间
		
		Servo_Angle1(140);  // 设置舵机1角度为140度
		Servo_Angle4(35);   // 设置舵机4角度为35度
		HAL_Delay(SpeedDelay+80);  // 延迟指定时间(比正常延迟长80ms)
		
		Action_Mode=2;  // 切换到模式2(可能是默认站立模式)
		TiaoTurn=0;     // 切换跳跃交替标志
	}
}

// 向后跳跃动作函数
void Action_JumpD(void)
{
	if(TiaoTurn2==0){  // 检查跳跃交替标志2
		Servo_Angle4(35);   // 设置舵机4角度为35度
		Servo_Angle1(140);  // 设置舵机1角度为140度
		HAL_Delay(SpeedDelay);  // 延迟指定时间
	
		Servo_Angle3(35);   // 设置舵机3角度为35度
		Servo_Angle2(140);  // 设置舵机2角度为140度
		HAL_Delay(SpeedDelay);  // 延迟指定时间
	
		Action_Mode=12;  // 切换到模式12
		TiaoTurn2=1;     // 切换跳跃交替标志2
	}
	else  // 交替执行另一种跳跃动作
	{
		Servo_Angle3(35);   // 设置舵机3角度为35度
		Servo_Angle2(140);  // 设置舵机2角度为140度
		HAL_Delay(SpeedDelay);  // 延迟指定时间
	
		Servo_Angle4(35);   // 设置舵机4角度为35度
		Servo_Angle1(140);  // 设置舵机1角度为140度
		HAL_Delay(SpeedDelay);  // 延迟指定时间
	
		Action_Mode=12;  // 切换到模式12
		TiaoTurn2=0;     // 切换跳跃交替标志2
	}
}

// 打招呼动作函数
void Action_Hello(void)
{
	Servo_Angle3(20);   // 设置舵机3角度为20度(后腿3向下)
	Servo_Angle4(45);   // 设置舵机4角度为45度(后腿4向前)
	HAL_Delay(80);      // 延迟80毫秒
	Servo_Angle1(90);   // 设置舵机1角度为90度(前腿1站立)
	while(Action_Mode==13)  // 循环执行，直到动作模式改变
	{
		if(Action_Mode!=13)break;  // 检查动作模式是否改变
		for(int i=0;i<=45;i++)  // 从0度到45度循环增加角度
		{
			if(Action_Mode!=13)break;  // 检查动作模式是否改变
			Servo_Angle2(i);  // 设置舵机2角度(抬起前腿2)
			HAL_Delay(SwingDelay);  // 延迟指定时间
		}
		for(int i=45;i>0;i--)  // 从45度到0度循环减少角度
		{
			if(Action_Mode!=13)break;  // 检查动作模式是否改变
			Servo_Angle2(i);  // 设置舵机2角度(放下前腿2)
			HAL_Delay(SwingDelay);  // 延迟指定时间
		}
		if(Action_Mode!=13)break;  // 检查动作模式是否改变
	}
}

// 伸懒腰动作函数
void Action_stretch(void)
{
	Servo_Angle3(90);  // 设置舵机3角度为90度(后腿3站立)
	Servo_Angle4(90);  // 设置舵机4角度为90度(后腿4站立)
	HAL_Delay(80);     // 延迟80毫秒
	for(int i=90;i>10;i--)  // 从90度到10度循环减少角度
	{
		Servo_Angle1(i);  // 设置舵机1角度(前腿1向下)
		Servo_Angle2(i);  // 设置舵机2角度(前腿2向下)
		if(Action_Mode!=14)break;  // 检查动作模式是否改变
		HAL_Delay(15);  // 延迟15毫秒
	}
	for(int i=10;i<90;i++)  // 从10度到90度循环增加角度
	{
		Servo_Angle1(i);  // 设置舵机1角度(前腿1向上)
		Servo_Angle2(i);  // 设置舵机2角度(前腿2向上)
		if(Action_Mode!=14)break;  // 检查动作模式是否改变
		HAL_Delay(15);  // 延迟15毫秒
	}
	for(int i=90;i<170;i++)  // 从90度到170度循环增加角度
	{
		Servo_Angle3(i);  // 设置舵机3角度(后腿3向上)
		Servo_Angle4(i);  // 设置舵机4角度(后腿4向上)
		if(Action_Mode!=14)break;  // 检查动作模式是否改变
		HAL_Delay(15);  // 延迟15毫秒
	}
	
	for(int i=170;i>90;i--)  // 从170度到90度循环减少角度
	{
		Servo_Angle3(i);  // 设置舵机3角度(后腿3向下)
		Servo_Angle4(i);  // 设置舵机4角度(后腿4向下)
		if(Action_Mode!=14)break;  // 检查动作模式是否改变
		HAL_Delay(15);  // 延迟15毫秒
	}
	if(Action_Mode==14)  // 如果仍在伸懒腰模式
	Action_Mode=15;      // 切换到模式15(后腿拉伸)
}

// 后腿拉伸动作函数
void Action_Lstretch(void)
{
	int breakvalue=1;  // 循环控制标志
	int temp=3;        // 重复次数计数器
	while(breakvalue)  // 循环执行
	{
		Servo_Angle1(90);   // 设置舵机1角度为90度(前腿1站立)
		Servo_Angle2(20);   // 设置舵机2角度为20度(前腿2向下)
		HAL_Delay(60);      // 延迟60毫秒
		Servo_Angle4(110);  // 设置舵机4角度为110度(后腿4向上)
		for(int i=90;i<180;i++)  // 从90度到180度循环增加角度
		{
			if(Action_Mode!=15)break;  // 检查动作模式是否改变
			Servo_Angle3(i);  // 设置舵机3角度(后腿3向上)
			HAL_Delay(6);     // 延迟6毫秒
		}
		while(temp && Action_Mode==15)  // 重复3次小幅摆动
		{
			for(int i=180;i>150;i--)  // 从180度到150度循环减少角度
			{
				if(Action_Mode!=15)break;  // 检查动作模式是否改变
				Servo_Angle3(i);  // 设置舵机3角度(后腿3向下)
				HAL_Delay(15);    // 延迟15毫秒
			}
			temp--;  // 减少重复次数计数器
		}
		if(Action_Mode!=15)break;  // 检查动作模式是否改变
		HAL_Delay(100);  // 延迟100毫秒
		Servo_Angle1(90);  // 设置舵机1角度为90度(前腿1站立)
		Servo_Angle2(90);  // 设置舵机2角度为90度(前腿2站立)
		if(Action_Mode!=15)break;  // 检查动作模式是否改变
		HAL_Delay(80);     // 延迟80毫秒
		Servo_Angle3(90);  // 设置舵机3角度为90度(后腿3站立)
		Servo_Angle4(90);  // 设置舵机4角度为90度(后腿4站立)
		HAL_Delay(100);    // 延迟100毫秒
		if(Action_Mode!=15)break;  // 检查动作模式是否改变
		
		temp=3;  // 重置重复次数计数器
		
		Servo_Angle2(90);   // 设置舵机2角度为90度(前腿2站立)
		Servo_Angle1(20);   // 设置舵机1角度为20度(前腿1向下)
		if(Action_Mode!=15)break;  // 检查动作模式是否改变
		HAL_Delay(60);      // 延迟60毫秒
		Servo_Angle3(110);  // 设置舵机3角度为110度(后腿3向上)
		for(int i=90;i<180;i++)  // 从90度到180度循环增加角度
		{
			if(Action_Mode!=15)break;  // 检查动作模式是否改变
			Servo_Angle4(i);  // 设置舵机4角度(后腿4向上)
			HAL_Delay(6);     // 延迟6毫秒
		}
		while(temp && Action_Mode==15)  // 重复3次小幅摆动
		{
			for(int i=180;i>150;i--)  // 从180度到150度循环减少角度
			{
				if(Action_Mode!=15)break;  // 检查动作模式是否改变
				Servo_Angle4(i);  // 设置舵机4角度(后腿4向下)
				HAL_Delay(15);    // 延迟15毫秒
			}
			temp--;  // 减少重复次数计数器
		}
		if(Action_Mode==15)  // 如果仍在后腿拉伸模式
		Action_Mode=2;       // 切换到模式2(可能是默认站立模式)
		
		breakvalue=0;  // 结束循环
	}
}