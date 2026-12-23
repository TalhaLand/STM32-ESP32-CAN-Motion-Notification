#include "cjmcu_9930.h"

void id_control(CJM_t * cjm)
{
	HAL_I2C_Mem_Read(cjm->hi2c, CJMCU_9930_Slave_Address, Commmand | CJM_id, I2C_MEMADD_SIZE_8BIT, &cjm->id, sizeof(cjm->id), 100);

}

void sensor_config(CJM_t * cjm)
{

	/*	ayar yapicaz diye enable kapattik  */
	uint8_t deger = 0x00;
	HAL_I2C_Mem_Write(cjm->hi2c, CJMCU_9930_Slave_Address, Commmand | enable_cjm, I2C_MEMADD_SIZE_8BIT, &deger, 1, 100);

	/*datasheet öerilen süre */
	deger = 0xff;
	HAL_I2C_Mem_Write(cjm->hi2c, CJMCU_9930_Slave_Address, Commmand | PPTIME, I2C_MEMADD_SIZE_8BIT, &deger, 1, 100);


	/*datasheet öerilen süre */
	deger = 0x00;
	HAL_I2C_Mem_Write(cjm->hi2c, CJMCU_9930_Slave_Address, Commmand | PILT1, I2C_MEMADD_SIZE_8BIT, &deger, 1, 100);
	HAL_I2C_Mem_Write(cjm->hi2c, CJMCU_9930_Slave_Address, Commmand | PILT2, I2C_MEMADD_SIZE_8BIT, &deger, 1, 100);



	/* hareket algilama esigi*/
	uint16_t esik = 300;
	uint8_t dusuk  = esik & 0xFF;
	uint8_t yuksek = esik >> 8;

	HAL_I2C_Mem_Write(cjm->hi2c, CJMCU_9930_Slave_Address, (Commmand | 0x0A), I2C_MEMADD_SIZE_8BIT, &dusuk, 1, 100);
	HAL_I2C_Mem_Write(cjm->hi2c, CJMCU_9930_Slave_Address, (Commmand | 0x0B), I2C_MEMADD_SIZE_8BIT, &yuksek, 1, 100);


	/** üst üste iki hareket gecerse algimalama**/
	deger = 0x10;
	HAL_I2C_Mem_Write(cjm->hi2c, CJMCU_9930_Slave_Address, Commmand | PERS, I2C_MEMADD_SIZE_8BIT, &deger, 1, 100);


	/*	önerilen darbe miktarı anlamadım			*/
	deger = 0x08;
	HAL_I2C_Mem_Write(cjm->hi2c, CJMCU_9930_Slave_Address, Commmand | PPULSE, I2C_MEMADD_SIZE_8BIT, &deger, 1, 100);

	/*diyiot aktif ettik led diyotu			*/
	deger = 0x28;
	HAL_I2C_Mem_Write(cjm->hi2c, CJMCU_9930_Slave_Address, Commmand | DIODE_CONTROL, I2C_MEMADD_SIZE_8BIT, &deger, 1, 100);

	/*	ayar yapicaz diye enable kapattik  */
	deger = 0x25;
	HAL_I2C_Mem_Write(cjm->hi2c, CJMCU_9930_Slave_Address, Commmand | enable_cjm, I2C_MEMADD_SIZE_8BIT, &deger, 1, 100);


	/* kesme bayragini temizledik */
	deger = 0xE5;
	HAL_I2C_Master_Transmit(cjm->hi2c, CJMCU_9930_Slave_Address, &deger, 1, 100);

}
