/**
  ******************************************************************************
  * @file    MPU.h
  * @brief   This file contains all the function prototypes for
  *          the gpio.c file
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2024 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MPU_H__
#define __MPU_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "i2c.h"
#include <math.h>

#include "cmsis_os.h"

extern osMutexId_t IICMutex1Handle;
#define MPU6050Addr 0xD0
	
#define	MPU6050_SMPLRT_DIV		0x19
#define	MPU6050_CONFIG			0x1A
#define	MPU6050_GYRO_CONFIG		0x1B
#define	MPU6050_ACCEL_CONFIG	0x1C

#define	MPU6050_ACCEL_XOUT_H	0x3B
#define	MPU6050_ACCEL_XOUT_L	0x3C
#define	MPU6050_ACCEL_YOUT_H	0x3D
#define	MPU6050_ACCEL_YOUT_L	0x3E
#define	MPU6050_ACCEL_ZOUT_H	0x3F
#define	MPU6050_ACCEL_ZOUT_L	0x40
#define	MPU6050_TEMP_OUT_H		0x41
#define	MPU6050_TEMP_OUT_L		0x42
#define	MPU6050_GYRO_XOUT_H		0x43
#define	MPU6050_GYRO_XOUT_L		0x44
#define	MPU6050_GYRO_YOUT_H		0x45
#define	MPU6050_GYRO_YOUT_L		0x46
#define	MPU6050_GYRO_ZOUT_H		0x47
#define	MPU6050_GYRO_ZOUT_L		0x48

#define	MPU6050_PWR_MGMT_1		0x6B
#define	MPU6050_PWR_MGMT_2		0x6C
#define	MPU6050_WHO_AM_I		0x75
#define FIFO_R_W             0x74
#define	MPU6050_INTBP_CFG_REG		0X37	
#define	MPU6050_FIFO_EN_REG		0X23	
#define MPU6050_INT_EN_REG			0X38	
#define MPU6050_USER_CTRL_REG		0X6A	//用户控制寄存器


void MPU6050_Init(void);//初始化
uint8_t MPU6050_Read(uint16_t addr);//读;
void MPU6050_Write(uint16_t addr,uint8_t data);//写
int16_t MPU6050_acc_x(void); //x重力感应
int16_t MPU6050_acc_y(void); //y重力感应
int16_t MPU6050_acc_z(void); //z重力感应
int16_t MPU6050_temp(void); //温度
int16_t MPU6050_gy_x(void); //x角速度
int16_t MPU6050_gy_y(void); //y角速度
int16_t MPU6050_gy_z(void); //z角速度
uint8_t I2C_WriteRegister(uint16_t addr,uint16_t reg,uint16_t len,uint8_t *buf);
uint8_t I2C_ReadRegister(uint16_t addr,uint16_t reg,uint16_t len,uint8_t *buf);
#ifdef __cplusplus
}
#endif
#endif /*__ GPIO_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
