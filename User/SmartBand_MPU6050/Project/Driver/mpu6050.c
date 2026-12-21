#include "mpu6050.h"
#include "myiic.h"
#include "systick.h"

/* 写单个寄存器 */
static void MPU6050_WriteReg(uint8_t reg, uint8_t val)
{
    MyIIC_Start();
    MyIIC_SendByte(MPU6050_ADDR_WRITE);
    MyIIC_WaitAck();
    MyIIC_SendByte(reg);
    MyIIC_WaitAck();
    MyIIC_SendByte(val);
    MyIIC_WaitAck();
    MyIIC_Stop();
}

/* 读单个寄存器 */
static uint8_t MPU6050_ReadReg(uint8_t reg)
{
    uint8_t val;

    MyIIC_Start();
    MyIIC_SendByte(MPU6050_ADDR_WRITE);
    MyIIC_WaitAck();
    MyIIC_SendByte(reg);
    MyIIC_WaitAck();

    MyIIC_Start();
    MyIIC_SendByte(MPU6050_ADDR_READ);
    MyIIC_WaitAck();
    val = MyIIC_ReadByte();
    MyIIC_NoAck();
    MyIIC_Stop();
    return val;
}

/* 从 reg 开始连续读 len 字节 */
static void MPU6050_ReadRegs(uint8_t reg, uint8_t *buf, uint8_t len)
{
    uint8_t i;

    MyIIC_Start();
    MyIIC_SendByte(MPU6050_ADDR_WRITE);
    MyIIC_WaitAck();
    MyIIC_SendByte(reg);
    MyIIC_WaitAck();

    MyIIC_Start();
    MyIIC_SendByte(MPU6050_ADDR_READ);
    MyIIC_WaitAck();
    for (i = 0; i < len; i++) {
        buf[i] = MyIIC_ReadByte();
        if (i < len - 1) MyIIC_Ack();
        else             MyIIC_NoAck();
    }
    MyIIC_Stop();
}

uint8_t MPU6050_Init(void)
{
    uint8_t id;

    MyIIC_Init();
    delay_ms(50);

    /* 复位, 唤醒并选用内部时钟源 */
    MPU6050_WriteReg(MPU6050_PWR_MGMT_1, 0x80);
    delay_ms(50);
    MPU6050_WriteReg(MPU6050_PWR_MGMT_1, 0x00);
    delay_ms(10);

    /* 采样率分频: 1kHz / (1+7) = 125Hz */
    MPU6050_WriteReg(MPU6050_SMPLRT_DIV, 0x07);
    /* 配置: 外部同步关闭, DLPF = 1 (约 188Hz 带宽) */
    MPU6050_WriteReg(MPU6050_CONFIG, 0x01);
    /* 陀螺仪量程 +/-250 deg/s */
    MPU6050_WriteReg(MPU6050_GYRO_CONFIG, 0x00);
    /* 加速度量程 +/-2g (灵敏度 16384 LSB/g) */
    MPU6050_WriteReg(MPU6050_ACCEL_CONFIG, 0x00);
    delay_ms(10);

    id = MPU6050_ReadReg(MPU6050_WHO_AM_I);
    return (id == 0x68) ? 0 : 1;   /* 0 = 成功 */
}

void MPU6050_ReadAll(MPU6050_Data *data)
{
    uint8_t buf[14];

    MPU6050_ReadRegs(MPU6050_ACCEL_XOUT_H, buf, 14);

    data->ax = (int16_t)((uint16_t)buf[0]  << 8 | buf[1]);
    data->ay = (int16_t)((uint16_t)buf[2]  << 8 | buf[3]);
    data->az = (int16_t)((uint16_t)buf[4]  << 8 | buf[5]);
    data->temp = (int16_t)((uint16_t)buf[6]  << 8 | buf[7]);
    data->gx = (int16_t)((uint16_t)buf[8]  << 8 | buf[9]);
    data->gy = (int16_t)((uint16_t)buf[10] << 8 | buf[11]);
    data->gz = (int16_t)((uint16_t)buf[12] << 8 | buf[13]);
}

void MPU6050_ReadAccel(MPU6050_Data *data)
{
    uint8_t buf[6];

    MPU6050_ReadRegs(MPU6050_ACCEL_XOUT_H, buf, 6);

    data->ax = (int16_t)((uint16_t)buf[0] << 8 | buf[1]);
    data->ay = (int16_t)((uint16_t)buf[2] << 8 | buf[3]);
    data->az = (int16_t)((uint16_t)buf[4] << 8 | buf[5]);
}
