//
// Created by 30720 on 2026/3/4.
//

#ifndef MOTOR_MOTOR_H
#define MOTOR_MOTOR_H
#include "stm32f1xx_hal.h"
//引脚定义
#define MOTOR1_IN1_PIN    GPIO_PIN_0
#define MOTOR1_IN1_PORT   GPIOA
#define MOTOR1_IN2_PIN    GPIO_PIN_1
#define MOTOR1_IN2_PORT   GPIOA

#define MOTOR2_IN1_PIN    GPIO_PIN_2
#define MOTOR2_IN1_PORT   GPIOA
#define MOTOR2_IN2_PIN    GPIO_PIN_3
#define MOTOR2_IN2_PORT   GPIOA

#define MOTOR3_IN1_PIN    GPIO_PIN_4
#define MOTOR3_IN1_PORT   GPIOA
#define MOTOR3_IN2_PIN    GPIO_PIN_5
#define MOTOR3_IN2_PORT   GPIOA



#define PWM_TIM           htim2
#define MOTOR1_PWM_CH     TIM_CHANNEL_1
#define MOTOR2_PWM_CH     TIM_CHANNEL_2
#define MOTOR3_PWM_CH     TIM_CHANNEL_3


#define PWM_MAX           999
extern TIM_HandleTypeDef htim2;

//结构体定义

// 电机编号枚举
typedef enum {
    MOTOR_NUM_1 = 1,
    MOTOR_NUM_2 = 2,
    MOTOR_NUM_3 = 3
} Motor_Num;

// 电机方向
typedef enum {
    MOTOR_DIR_FORWARD = 1,  // 正转
    MOTOR_DIR_BACKWARD = 0, // 反转
    MOTOR_DIR_BRAKE = 2     // 刹车
} Motor_Dir;

// PWM通道
typedef enum {
    MOTOR_PWM_CH1 = MOTOR1_PWM_CH,
    MOTOR_PWM_CH2 = MOTOR2_PWM_CH,
    MOTOR_PWM_CH3 = MOTOR3_PWM_CH
} Motor_PwmCh;

// 电机驱动结构体
typedef struct {
    GPIO_TypeDef *GPIOx[2];
    uint16_t GPIO_Pin_in[2];
    Motor_Num motor_num;     // 替换原uint8_t motor_num
    Motor_PwmCh motor_pwm;   // 替换原Motor_pwm
} motor_driver;


// 函数声明
void Motor_Init(void);
void motor_Init(motor_driver *user_motor, Motor_Num num, GPIO_TypeDef *GPIOx_1, GPIO_TypeDef *GPIOx_2,
                uint16_t GPIO_Pin_1, uint16_t GPIO_Pin_2, Motor_PwmCh user_pwm);
void Motor_Setting(motor_driver *user_motor, Motor_Dir dir, uint16_t pwm);
void Motor_Set_GPIO(GPIO_TypeDef *GPIOx1, uint16_t IN1_Pin,
                    GPIO_TypeDef *GPIOx2, uint16_t IN2_Pin,
                    uint8_t in1_state, uint8_t in2_state);
void Motor_Set(Motor_Num motor, Motor_Dir dir, uint16_t pwm);
void Left_Forward(uint16_t pwm);
void Left_Back(uint16_t pwm);
void Right_Forward(uint16_t pwm);
void Right_Back(uint16_t pwm);
void Car_Forward(uint16_t pwm);
void Car_Back(uint16_t pwm);
void Car_Left(uint16_t pwm);
void Car_Right(uint16_t pwm);
void Car_Stop(void);
#endif //MOTOR_MOTOR_H