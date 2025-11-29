/**
公众号：驽马电子DIY
关注公众号之后，直接回复消息：stm32获得资料下载，资料/视频同步更新
配套购买实验器材可提供售后免费技术讲解服务
也可单独收费提供技术支持服务
淘宝店铺可购买开发套件
淘宝搜索：驽马匠人电子DIY
淘宝地址：https://nmdz.taobao.com/

*/
#include "mpu6050.h"
#include "gpio.h"

void MPU6050_Init(void)//初始化
{
	if(MPU6050_Read(MPU6050_WHO_AM_I)==0x68)//检测
	{
		MPU6050_Write(MPU6050_PWR_MGMT_1,0x80);//设备复位
		HAL_Delay(100);
		MPU6050_Write(MPU6050_ACCEL_CONFIG,0x0);//改加速度量程2g
		MPU6050_Write(MPU6050_GYRO_CONFIG,0x18);//改角速度量程2000°
		MPU6050_Write(MPU6050_SMPLRT_DIV,0x04);//采样率
		
		MPU6050_Write(MPU6050_INT_EN_REG,0x00);//关闭所有中断
		MPU6050_Write(MPU6050_USER_CTRL_REG,0X00);//I2C主模式关闭
		MPU6050_Write(MPU6050_PWR_MGMT_1,0x00);//唤醒
	}
}
void MPU6050_Write(uint16_t addr,uint8_t data)//写
{
	I2C_WriteRegister(MPU6050Addr,addr,1,&data);
}
uint8_t MPU6050_Read(uint16_t addr)//读
{
	uint8_t data;
	I2C_ReadRegister(MPU6050Addr, addr, 1, &data);
	return data;
}
//X,Y,Z读数据时需要组合
int16_t MPU6050_acc_x(void) //x加速度
{
	int16_t x=0;
	x=MPU6050_Read(MPU6050_ACCEL_XOUT_H)<<8;
	x=x|MPU6050_Read(MPU6050_ACCEL_XOUT_L);
	return x;
}
int16_t MPU6050_acc_y(void) //y加速度
{
	int16_t y=0;
	y=MPU6050_Read(MPU6050_ACCEL_YOUT_H)<<8;
	y=y|MPU6050_Read(MPU6050_ACCEL_YOUT_L);
	return y;
}
int16_t MPU6050_acc_z(void) //z加速度
{
	int16_t z=0;
	z=MPU6050_Read(MPU6050_ACCEL_ZOUT_H)<<8;
	z=z|MPU6050_Read(MPU6050_ACCEL_ZOUT_L);
	return z;
}
int16_t MPU6050_temp(void) //温度
{
	int16_t t=0;
	t=MPU6050_Read(MPU6050_TEMP_OUT_H)<<8;
	t=t|MPU6050_Read(MPU6050_TEMP_OUT_L);
	return t/340.0f + 36.53f;
}
int16_t MPU6050_gy_x(void) //x角速度
{
	int16_t x=0;
	x=MPU6050_Read(MPU6050_GYRO_XOUT_H)<<8;
	x=x|MPU6050_Read(MPU6050_GYRO_XOUT_L);
	return x;
}
int16_t MPU6050_gy_y(void) //y角速度
{
	int16_t y=0;
	y=MPU6050_Read(MPU6050_GYRO_YOUT_H)<<8;
	y=y|MPU6050_Read(MPU6050_GYRO_YOUT_L);
	return y;
}
int16_t MPU6050_gy_z(void) //z角速度
{
	int16_t z=0;
	z=MPU6050_Read(MPU6050_GYRO_ZOUT_H)<<8;
	z=z|MPU6050_Read(MPU6050_GYRO_ZOUT_L);
	return z;
}
//IIC连续写
//addr:器件地址 
//reg:寄存器地址
//len:写入长度
//buf:数据区
//返回值:0,正常
//    其他,错误代码
uint8_t I2C_WriteRegister(uint16_t addr,uint16_t reg,uint16_t len,uint8_t *buf)
{	 
	HAL_StatusTypeDef status = HAL_OK;
  status = HAL_I2C_Mem_Write(&hi2c1, addr, reg, len,buf, len,HAL_MAX_DELAY);
   if (status != HAL_OK) {
		 //写错误
   }
   while (HAL_I2C_IsDeviceReady(&hi2c1, addr, 0xff, 0xff) == HAL_TIMEOUT);
   while (HAL_I2C_GetState(&hi2c1) != HAL_I2C_STATE_READY) {

   }
	return 0;	
} 
//IIC连续读
//addr:器件地址
//reg:要读取的寄存器地址
//len:要读取的长度
//buf:读取到的数据存储区
//返回值:0,正常
//    其他,错误代码
uint8_t I2C_ReadRegister(uint16_t addr,uint16_t reg,uint16_t len,uint8_t *buf)
{
	HAL_StatusTypeDef status = HAL_OK;
  status =HAL_I2C_Mem_Read(&hi2c1,addr ,reg,len,buf,len,HAL_MAX_DELAY);
  if (status != HAL_OK) {
		//读取错误
  }
  while (HAL_I2C_IsDeviceReady(&hi2c1, addr,0xff, 0xff) == HAL_TIMEOUT);
  while (HAL_I2C_GetState(&hi2c1) != HAL_I2C_STATE_READY) {
  }
	return 0;	
	
	
		 
}
