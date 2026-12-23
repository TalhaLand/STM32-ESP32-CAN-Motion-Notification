
#ifndef INC_MCP2515_H_
#define INC_MCP2515_H_


#include "main.h"
#include "stdio.h"
#include "stdbool.h"

#define RESET_MSP					0xC0
#define Write_mcp_registar			0x02
#define Read_mcp_registar			0x03


//mesaj gönderme için bit
#define TXB0CTRL					0x30

//11 bitlik id
#define TXB0SIDH					0x31
#define TXB0SIDL					0x32

#define TXB0DLC						0x35
#define TXB0Dm						0x36

#define CANCTRL						0x0F


#define CNF1						0x2A
#define CNF2						0x29
#define CNF3						0x28

#define CANINTF						0x2C
#define CANINTE						0x2B
#define CANSTAT 					0x0E  // hangi modda oldugumu kontrol ediyoruz

#define RXB0CTRL					0x60

#define READ_RXB0					0x90 // sayfa67 ve 68den bulduk bu degerleri
#define READ_RXB1					0x94

#define iletim_hata_sayac_reg			0x1C


typedef enum
{

	normal 			 = 0x00,
	loopback		 = 0x40,
	config_mode	 = 0x80

}mod_t;


typedef enum
{

	low_speed_125kb,
	med_speed_250kb,
	high_speed_500kb


}CNF_speed;

typedef enum
{

	filter_accept_all = 0x64,
	filter_by_id = 0x04

}filter_t;



typedef struct
{
	SPI_HandleTypeDef *hspi;
	uint8_t tx_mesaj_var;

	uint8_t iletim_error , oncelik_kaybi;
	uint8_t mod_settings, config_hata, mod_secim_hata, bit_config_hata;
	uint8_t mesaj_yok, RX1_mesaj_Var, RX0_mesaj_var;
	uint8_t receive_data[8];
	uint8_t receive_lenght;
	uint16_t receive_id , baglanti_hatasi;
	uint8_t config_mod;
	uint8_t cnf1_hata, cnf2_hata, cnf3_hata	, iletim_Hata_syac;
	HAL_StatusTypeDef spi_iletildi, spi_alindi;
	uint8_t miso_hata, mosi_hata;
	uint8_t toplam_value;
	uint8_t saglik_kontrol_Gecti, saglik_kontrol_kaldi;
	bool mesaj_iletildi, spi_tx_hata, spi_rx_hata;

	mod_t saglik_control_mod;
	CNF_speed saglik_control_cnf, CNF2_control_Rapor;
	filter_t filter_control;

}mcp_t;



uint8_t mcp2515_init(mcp_t *mcp, mod_t mod , CNF_speed speed, filter_t filter_mod);

void mcp_Reset(mcp_t *mcp);

uint8_t mod_select(mcp_t *mcp, mod_t mod);

uint8_t bit_Config(mcp_t *mcp, CNF_speed speed);

uint8_t hata_control(mcp_t *mcp);

void mcp_filter_setting(mcp_t *mcp, filter_t filter_mod);

uint8_t baglanti_control(mcp_t *mcp);

uint8_t mcp_send_message(mcp_t *mcp, uint16_t id, uint8_t *message, uint8_t lengt);

uint8_t mcp_receive_message(mcp_t *mcp);

uint8_t config_settings(mcp_t *mcp);

void mcp2515_write_reg(mcp_t *mcp, uint8_t addr, uint8_t data);

uint8_t mcp2515_read_reg(mcp_t *mcp, uint8_t addr);

uint8_t saglik_control(mcp_t *mcp);
void CS_Low();
void CS_High();

#endif /* INC_MCP2515_H_ */
