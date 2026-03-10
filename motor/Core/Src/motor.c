//
// Created by 30720 on 2026/3/4.
//
#include "motor.h"
#include<stdint.h>
//GPIO方向控制

motor_driver user_motor[3] = {0};
void Motor_Set_GPIO(GPIO_TypeDef *GPIOx1, uint16_t IN1_Pin,
                    GPIO_TypeDef *GPIOx2, uint16_t IN2_Pin,
                    uint8_t in1_state, uint8_t in2_state)
{
    HAL_GPIO_WritePin(GPIOx1, IN1_Pin, in1_state);
    HAL_GPIO_WritePin(GPIOx2, IN2_Pin, in2_state);
}
// 单个电机控制
void Motor_Set(Motor_Num motor, Motor_Dir dir, uint16_t pwm)
{
    if(pwm > PWM_MAX) pwm = PWM_MAX;

    switch(motor)
    {
        case MOTOR_NUM_1: // 电机1
            if(dir == MOTOR_DIR_FORWARD) { // 正转：IN1=1、IN2=0
                Motor_Set_GPIO(MOTOR1_IN1_PORT, MOTOR1_IN1_PIN,
                               MOTOR1_IN2_PORT, MOTOR1_IN2_PIN, 1, 0);
            }
            else if(dir == MOTOR_DIR_BACKWARD) { // 反转：IN1=0、IN2=1
                Motor_Set_GPIO(MOTOR1_IN1_PORT, MOTOR1_IN1_PIN,
                               MOTOR1_IN2_PORT, MOTOR1_IN2_PIN, 0, 1);
            }
            else if(dir == MOTOR_DIR_BRAKE) { // 刹车：IN1=1、IN2=1
                Motor_Set_GPIO(MOTOR1_IN1_PORT, MOTOR1_IN1_PIN,
                               MOTOR1_IN2_PORT, MOTOR1_IN2_PIN, 1, 1);
            }
            __HAL_TIM_SET_COMPARE(&PWM_TIM, MOTOR1_PWM_CH, pwm);
            break;

        case MOTOR_NUM_2: // 电机2
            if(dir == MOTOR_DIR_FORWARD) {
                Motor_Set_GPIO(MOTOR2_IN1_PORT, MOTOR2_IN1_PIN,
                               MOTOR2_IN2_PORT, MOTOR2_IN2_PIN, 1, 0);
            }
            else if(dir == MOTOR_DIR_BACKWARD) {
                Motor_Set_GPIO(MOTOR2_IN1_PORT, MOTOR2_IN1_PIN,
                               MOTOR2_IN2_PORT, MOTOR2_IN2_PIN, 0, 1);
            }
            else if(dir == MOTOR_DIR_BRAKE) {
                Motor_Set_GPIO(MOTOR2_IN1_PORT, MOTOR2_IN1_PIN,
                               MOTOR2_IN2_PORT, MOTOR2_IN2_PIN, 1, 1);
            }
            __HAL_TIM_SET_COMPARE(&PWM_TIM, MOTOR2_PWM_CH, pwm);
            break;

        case MOTOR_NUM_3: // 电机3
            if(dir == MOTOR_DIR_FORWARD) {
                Motor_Set_GPIO(MOTOR3_IN1_PORT, MOTOR3_IN1_PIN,
                               MOTOR3_IN2_PORT, MOTOR3_IN2_PIN, 1, 0);
            }
            else if(dir == MOTOR_DIR_BACKWARD) {
                Motor_Set_GPIO(MOTOR3_IN1_PORT, MOTOR3_IN1_PIN,
                               MOTOR3_IN2_PORT, MOTOR3_IN2_PIN, 0, 1);
            }
            else if(dir == MOTOR_DIR_BRAKE) {
                Motor_Set_GPIO(MOTOR3_IN1_PORT, MOTOR3_IN1_PIN,
                               MOTOR3_IN2_PORT, MOTOR3_IN2_PIN, 1, 1);
            }
            __HAL_TIM_SET_COMPARE(&PWM_TIM, MOTOR3_PWM_CH, pwm);
            break;
    }
}
//新的电机初始化函数

void motor_Init(motor_driver *user_motor,Motor_Num num, GPIO_TypeDef *GPIOx_1, GPIO_TypeDef *GPIOx_2, uint16_t GPIO_Pin_1,uint16_t GPIO_Pin_2,Motor_PwmCh user_pwm) {
    user_motor->GPIOx[0] = GPIOx_1;
    user_motor->GPIOx[1] = GPIOx_2;
    user_motor->GPIO_Pin_in[0] = GPIO_Pin_1;
    user_motor->GPIO_Pin_in[1] = GPIO_Pin_2;
    user_motor->motor_num = num;
    user_motor->motor_pwm = user_pwm;
}

// 初始化方向GPIO
void Motor_Init(void) {
    GPIO_InitTypeDef gpio_conf = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();

    gpio_conf.Mode = GPIO_MODE_OUTPUT_PP;
    gpio_conf.Pull = GPIO_NOPULL;
    gpio_conf.Speed = GPIO_SPEED_FREQ_LOW;

    // 电机1引脚初始化
    gpio_conf.Pin = MOTOR1_IN1_PIN | MOTOR1_IN2_PIN;
    HAL_GPIO_Init(MOTOR1_IN1_PORT, &gpio_conf);

    // 电机2引脚初始化
    gpio_conf.Pin = MOTOR2_IN1_PIN | MOTOR2_IN2_PIN;
    HAL_GPIO_Init(MOTOR2_IN1_PORT, &gpio_conf);

    // 电机3引脚初始化
    gpio_conf.Pin = MOTOR3_IN1_PIN | MOTOR3_IN2_PIN;
    HAL_GPIO_Init(MOTOR3_IN1_PORT, &gpio_conf);
}
// 左轮：电机1 | 中轮：电机2 | 右轮：电机3
void Left_Forward(uint16_t pwm)  { Motor_Set(MOTOR_NUM_1, MOTOR_DIR_FORWARD, pwm); }
void Left_Back(uint16_t pwm)     { Motor_Set(MOTOR_NUM_1, MOTOR_DIR_BACKWARD, pwm); }
void Right_Forward(uint16_t pwm) { Motor_Set(MOTOR_NUM_3, MOTOR_DIR_FORWARD, pwm); }
void Right_Back(uint16_t pwm)    { Motor_Set(MOTOR_NUM_3, MOTOR_DIR_BACKWARD, pwm); }

// 整车前进：3电机全部正转
void Car_Forward(uint16_t pwm) {
    Left_Forward(pwm);
    Motor_Set(MOTOR_NUM_2, MOTOR_DIR_FORWARD, pwm); // 中轮前进
    Right_Forward(pwm);
}

// 整车后退：3电机全部反转
void Car_Back(uint16_t pwm) {
    Left_Back(pwm);
    Motor_Set(MOTOR_NUM_2, MOTOR_DIR_BACKWARD, pwm); // 中轮后退
    Right_Back(pwm);
}

// 左转：左轮低速+中轮/右轮全速（保证转向力矩）
void Car_Left(uint16_t pwm) {
    Left_Forward(pwm/3);       // 左轮慢
    Motor_Set(MOTOR_NUM_2, MOTOR_DIR_FORWARD, pwm); // 中轮全速
    Right_Forward(pwm);        // 右轮全速
}

// 右转：右轮低速+左轮/中轮全速
void Car_Right(uint16_t pwm) {
    Left_Forward(pwm);         // 左轮全速
    Motor_Set(MOTOR_NUM_2, MOTOR_DIR_FORWARD, pwm); // 中轮全速
    Right_Forward(pwm/3);      // 右轮慢
}

// 停车：3电机全部刹车
void Car_Stop(void) {
    Motor_Set(MOTOR_NUM_1, MOTOR_DIR_BRAKE, 0);
    Motor_Set(MOTOR_NUM_2, MOTOR_DIR_BRAKE, 0);
    Motor_Set(MOTOR_NUM_3, MOTOR_DIR_BRAKE, 0);
}
