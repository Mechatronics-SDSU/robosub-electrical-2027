/*
 * bar02.h
 *
 *  Created on: Nov 29, 2026
 *      Author:SCHMAVID
 */
#ifndef BAR02_H
#define BAR02_H

#include "main.h"

typedef struct
{
    int32_t pressure_mbar_x100;
    int32_t temperature_c_x100;
    float depth_m;
} BAR02_Data;

HAL_StatusTypeDef BAR02_Init(void);
HAL_StatusTypeDef BAR02_Read(BAR02_Data *data);

#endif
