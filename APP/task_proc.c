#include "task_proc.h"
// key
#define key_add_flag 1
#define key_reduce_flag 2
#define key_change_flag 3

uint8_t key_val, key_up, key_down, key_old;
uint32_t key_time = 0;

// motor
int speed = 0;
uint32_t motor_time = 0;
uint32_t mode_proc_time = 0;
uint8_t mode = 0;		 // 模式
uint8_t speed_stage = 0; // 范围0-4 风力的挡位

// 串口重定向
#include <stdio.h>
struct __FILE
{
  int handle;
  /* Whatever you require here. If the only file you are using is */
  /* standard output using printf() for debugging, no file handling */
  /* is required. */
};
/* FILE is typedef'd in stdio.h. */
FILE __stdout;
int fputc(int ch, FILE *f)
{
	HAL_UART_Transmit(&huart3, (uint8_t *)&ch, 1, 50);
  /* Your implementation of fputc(). */
  return ch;
}



// DHT11

uint32_t DHT11_time;
float temp;
float humi;

// disaplay
char tft_buff[50];
uint32_t tft_time = 0;

// battery
uint32_t battery_time = 0;
int battery;

// uart
extern uint8_t rx_data;
char rx_buff[50];
uint8_t rx_count;
uint32_t rx_time = 0;
uint32_t rx_clear_time = 0;
//MPU6050
uint8_t ID;
int16_t AccX, AccY, AccZ, Gyrox, Gyroy, Gyroz;
double roll, pitch, yaw;
float dt = 0.01f;  // 10ms
uint32_t mpu6050_tick = 0;


// 按键处理函数
void key_proc(void)
{
	if (uwTick - key_time < 100)
		return;
	key_time = uwTick;
	key_val = key_scan();
	key_down = key_val & (key_val ^ key_old);
	key_up = ~key_val & (key_val ^ key_old);
	key_old = key_val;

	if (key_down == key_add_flag && mode == 0) // 手动模式下才可以控制挡位
	{
		speed_stage++;
		if (speed_stage >= 4)
		{
			speed_stage = 4;
		}
	}
	if (key_down == key_reduce_flag && mode == 0)
	{
		speed_stage--;
		if (speed_stage >= 50)
		{
			speed_stage = 0;
		}
	}
}
// 处理温湿度传感器
void DHT11_proc(void)
{
	if (uwTick - DHT11_time < 100)
		return;
	DHT11_time = uwTick;
	uint8_t DHT11_state = 0;
	DHT11_state = DHT11_ReadData(&temp, &humi);
}

// 模式处理
void motor_proc(void)
{
	if (uwTick - motor_time < 10)
		return;
	motor_time = uwTick;
	if (mode == 1)
	{
		if (temp > 24 && temp < 25)
		{
			speed_stage = 0;
		}
		if (temp > 25 && temp < 26)
		{
			speed_stage = 1;
		}
		if (temp > 26 && temp < 27)
		{
			speed_stage = 2;
		}
		if (temp > 27 && temp < 28)
		{
			speed_stage = 3;
		}
		if (temp > 28 && temp < 29)
		{
			speed_stage = 4;
		}
	}
	
	
	if (speed_stage == 0)
	{
		speed = 0;
	}
	else if (speed_stage == 1)
	{
		speed = 25;
	}
	else if (speed_stage == 2)
	{
		speed = 50;
	}
	else if (speed_stage == 3)
	{
		speed = 75;
	}
	else if (speed_stage == 4)
	{
		speed = 100;
	}
	motor_turn(speed);
}
// 电量检测
void get_battery(void)
{
	if (uwTick - battery_time < 10)
		return;
	battery_time = uwTick;
	int temp = 0;
	for (int i = 0; i < 100; i++)
	{
		temp += Battery_GetRemaining();
	}
	battery = temp / 100;
}

void rx_proc(void) // 解析蓝牙传来的数据
{
	if (mode == 3)
	{
		if (rx_count == 1)
		{
			if (strcmp(rx_buff, "0") == 0)
			{
				speed_stage = 0;
				printf("Success\r\n");
			}
			if (strcmp(rx_buff, "1") == 0)
			{
				speed_stage = 1;
				printf("Success\r\n");
			}
			if (strcmp(rx_buff, "2") == 0)
			{
				speed_stage = 2;
				printf("Success\r\n");
			}
			if (strcmp(rx_buff, "3") == 0)
			{
				speed_stage = 3;
				printf("Success\r\n");
			}
			if (strcmp(rx_buff, "4") == 0)
			{
				speed_stage = 4;
				printf("Success\r\n");
			}
		}
		else
		{
			printf("Wrong");
		}

		rx_count = 0;
		memset(rx_buff, 0, 50);
	}
}

//MPU6505获取欧拉角
void mpu6050_proc(void) 
	{
	if (uwTick - mpu6050_tick < 10)
		return;  // 控制采样频率
	mpu6050_tick = uwTick;
	ID = MPU6050_GetID();
	MPU6050_RequestData_DMA();
	printf("%.2f,%.2f,%.2f\r\n", roll, pitch, yaw);
	if (MPU6050_IsDataReady()) 
	{
		MPU6050_ParseData(&AccX, &AccY, &AccZ, &Gyrox, &Gyroy, &Gyroz);
		MPU6050_GetEulerAngle_Comp(&roll, &pitch, &yaw, dt);
	}
}
//第五个模式位置模式 根据翻滚角进行模式切换
void site_proc(void)
{
	if(mode == 4)
	{
		if(pitch > -10 )
		{
			speed_stage = 0;
		}
		if ( pitch  < -10 && pitch > -25)
		{
			speed_stage = 1;
		}
		 if ( pitch  < -30 && pitch > -40)
		{
			speed_stage = 2;
		}
		 if ( pitch  < -40 && pitch > -50)
		{
			speed_stage = 3;
		}
		if(pitch < -60)
		{
			speed_stage = 4;
		}
		
	}
}








// 集中处理任务
void task_start(void)
{
	//	HC_ProcessBluetoothData();
	key_proc();
	DHT11_proc();
	motor_proc();
	get_battery();
	mpu6050_proc();
	site_proc();

	if (rx_count != 0) // 确保串口接收完整性
	{
		uint8_t temp = rx_count;
		HAL_Delay(1);
		if (rx_count == temp)
			rx_proc();
	}
}
