
#ifndef __DRV8833_H_
#define __DRV8833_H_

#include <stdint.h>
/**
 * @brief 衰减模式枚举
 */
typedef enum {
    SLOW_DECAY,  /**< 慢衰减模式 */
    FAST_DECAY   /**< 快衰减模式 */
} DecayMode;

/**
 * @brief 初始化DRV8833
 */
void DRV8833_Init(void);

/**
 * @brief 设置衰减模式
 * @param mode 衰减模式
 */
void DRV8833_SetDecayMode(DecayMode mode);

/**
 * @brief 控制小车前进
 * @param speed 速度值（0-100）
 */
void Forward(uint8_t speed1, uint8_t speed2, uint8_t speed3, uint8_t speed4);
/**
 * @brief 控制小车后退
 * @param speed 速度值（0-100）
 */
void Backward(uint8_t speed1, uint8_t speed2, uint8_t speed3, uint8_t speed4);

/**
 * @brief 控制小车向左平移
 * @param speed 速度值（0-100）
 */
void Move_Left(uint8_t speed1, uint8_t speed2, uint8_t speed3, uint8_t speed4);

/**
 * @brief 控制小车向右平移
 * @param speed 速度值（0-100）
 */
void Move_Right(uint8_t speed1, uint8_t speed2, uint8_t speed3, uint8_t speed4);

/**
 * @brief 控制小车左转
 * @param speed 速度值（0-100）
 */
void Turn_Left(uint8_t speed1, uint8_t speed2, uint8_t speed3, uint8_t speed4);

/**
 * @brief 控制小车右转
 * @param speed 速度值（0-100）
 */
void Turn_Right(uint8_t speed1, uint8_t speed2, uint8_t speed3, uint8_t speed4);
/**
 * @brief 控制机械臂向上
 * @param speed 速度值（0-100）
 */
void Move_UP(uint8_t speed);
/**
 * @brief 控制机械臂向下
 * @param speed 速度值（0-100）
 */
void Move_DOWN(uint8_t speed);
void Brake(void);
void UD_Brake(void);
#endif /* __DRV8833_H_ */
