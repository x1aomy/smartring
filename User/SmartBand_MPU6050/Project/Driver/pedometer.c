#include "pedometer.h"
#include "systick.h"
#include <math.h>

/* ============================================================
 * 简化计步算法 (基础效果: 晃动开发板即计步, 不强制步态识别)
 *
 * 原理:
 *   1) 读出三轴加速度(原始值, +/-2g 量程下 16384 LSB = 1g)
 *   2) 计算合向量 |a| = sqrt(ax^2+ay^2+az^2)
 *   3) 静止时 |a| 约等于 1g(16384), 晃动时明显偏离
 *   4) 用"动态基准 + 高/低阈值滞回"检测一次有效晃动:
 *        - |a| 偏离基准超过 HIGH 阈值 -> 进入峰值状态
 *        - 之后回落, 偏差低于 LOW 阈值 -> 记一步, 退出峰值状态
 *   5) 两次计步之间至少间隔 MIN_INTERVAL_MS, 防止一次晃动多次计数
 *
 * 说明: 这是"晃动计数"级别的基础算法, 不区分走路/跑步/抖动的步态,
 *       适合课程演示与基础计步效果。
 * ============================================================ */

#define ACCEL_1G_LSB        16384      /* +/-2g 量程下 1g 对应的 LSB */

/* 合向量偏离基准的阈值(单位 LSB)。经验值, 可按手感调整。 */
#define SHAKE_HIGH_LSB      6000       /* 超过此值认为开始一次晃动 */
#define SHAKE_LOW_LSB       2500       /* 回落到此值以下才计步(滞回) */

#define MIN_INTERVAL_MS     280        /* 两次计步最小间隔(ms) */

static uint32_t s_steps       = 0;
static uint32_t s_last_step_ms = 0;
static uint8_t  s_in_peak     = 0;     /* 当前是否处于一次晃动峰值中 */
static uint16_t s_magnitude   = 1000;  /* 最近一次合向量, 单位 mg */

void Pedometer_Init(void)
{
    s_steps = 0;
    s_last_step_ms = Systick_GetMs();
    s_in_peak = 0;
    s_magnitude = 1000;
}

uint32_t Pedometer_Update(MPU6050_Data *acc)
{
    float ax, ay, az;
    float mag;                 /* 合向量, LSB */
    float dev;                 /* 与 1g 基准的偏差绝对值, LSB */
    uint32_t now;

    ax = (float)acc->ax;
    ay = (float)acc->ay;
    az = (float)acc->az;

    mag = sqrtf(ax * ax + ay * ay + az * az);
    s_magnitude = (uint16_t)(mag * 1000.0f / ACCEL_1G_LSB);   /* 转成 mg */

    /* 偏差: 合向量与静止基准(1g)之差的绝对值 */
    dev = mag - (float)ACCEL_1G_LSB;
    if (dev < 0.0f) dev = -dev;

    now = Systick_GetMs();

    if (s_in_peak) {
        /* 处于峰值中: 等回落到低阈值以下才计一步 */
        if (dev < (float)SHAKE_LOW_LSB) {
            if ((now - s_last_step_ms) >= MIN_INTERVAL_MS) {
                s_steps++;
                s_last_step_ms = now;
            }
            s_in_peak = 0;
        }
    } else {
        /* 未处于峰值: 偏差超过高阈值则进入峰值状态 */
        if (dev > (float)SHAKE_HIGH_LSB) {
            s_in_peak = 1;
        }
    }

    return s_steps;
}

uint32_t Pedometer_GetSteps(void)
{
    return s_steps;
}

void Pedometer_Reset(void)
{
    s_steps = 0;
    s_last_step_ms = Systick_GetMs();
    s_in_peak = 0;
}

uint16_t Pedometer_GetMagnitude(void)
{
    return s_magnitude;
}
