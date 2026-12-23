#ifndef INC_CJMCU_9930_H_
#define INC_CJMCU_9930_H_

#include "main.h"

#define CJM_id						0x12
#define CJMCU_9930_Slave_Address 	(0x39 << 1)
#define Commmand					0x80


#define PPULSE						0x0E
#define DIODE_CONTROL				0x0F

#define enable_cjm					0x00
#define PPTIME						0x02
#define PILT1						0x08
#define PILT2 						0x09
#define PERS 						0x0C



typedef struct
{
	I2C_HandleTypeDef *hi2c;
	uint8_t id;

}CJM_t;


void id_control(CJM_t * cjm);


void sensor_config(CJM_t * cjm);


#endif /* INC_CJMCU_9930_H_ */
