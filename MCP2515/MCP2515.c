

#include "MCP2515.h"

uint8_t mcp2515_init(mcp_t *mcp, mod_t mod , CNF_speed speed, filter_t filter_mod)
{
	mcp_Reset(mcp);

	HAL_Delay(3);

	uint8_t flag = baglanti_control(mcp);

	if(flag != 1)
		return 0;

	flag = config_settings(mcp);

	if(flag != 1)
	{
		mcp->config_hata = 1;
		return 0;
	}

	flag = bit_Config(mcp, speed);

	if(flag != 1)
	{
		mcp->bit_config_hata = 1;
		return 0;

	}


	mcp_filter_setting(mcp, filter_mod);


	if(mod_select(mcp, mod) != 1)
	{
		mcp->mod_secim_hata = 1;
		return 0;

	}


	mcp->filter_control = filter_mod;
	mcp->saglik_control_mod = mod;
	mcp->saglik_control_cnf = speed;

	mcp->config_hata = 0;
	mcp->bit_config_hata = 0;
	mcp->mod_secim_hata = 0;
	mcp->cnf1_hata = 0;
	mcp->cnf2_hata = 0;
	mcp->cnf3_hata = 0;
	return 1;

}



void mcp2515_write_reg(mcp_t *mcp, uint8_t addr, uint8_t data)
{
    uint8_t tx[3] = {Write_mcp_registar, addr, data};

    CS_Low();
    mcp->spi_iletildi = HAL_SPI_Transmit(mcp->hspi, tx, 3, 100);
    CS_High();

    if(mcp->spi_iletildi != HAL_OK)
    {
        mcp->spi_tx_hata = true;
        uint32_t ilk_zaman = HAL_GetTick();
        while(HAL_GetTick() - ilk_zaman <= 20 && mcp->spi_tx_hata == true)
        {
            CS_Low();
            mcp->spi_iletildi = HAL_SPI_Transmit(mcp->hspi, tx, 3, 100);
            CS_High();

            if(mcp->spi_iletildi == HAL_OK)
            {
                mcp->spi_tx_hata = false;
            }
        }
    }
}

uint8_t mcp2515_read_reg(mcp_t *mcp, uint8_t addr)
{
    uint8_t tx[2] = {Read_mcp_registar, addr};
    uint8_t rx = 0;

    CS_Low();
    mcp->spi_iletildi	=	HAL_SPI_Transmit(mcp->hspi, tx, 2, 100);
    mcp->spi_alindi		= HAL_SPI_Receive(mcp->hspi, &rx, 1, 100);
    CS_High();

    if(mcp->spi_iletildi != HAL_OK ||mcp->spi_alindi != HAL_OK)
    {
    	mcp->spi_tx_hata = true;
    	mcp->spi_rx_hata = true;
    	uint32_t ilk_zaman = HAL_GetTick();
        while(HAL_GetTick() - ilk_zaman <= 5 && (mcp->spi_tx_hata == true || mcp->spi_rx_hata == true))
        {
            CS_Low();
            mcp->spi_iletildi	=	HAL_SPI_Transmit(mcp->hspi, tx, 2, 100);
            mcp->spi_alindi		= HAL_SPI_Receive(mcp->hspi, &rx, 1, 100);
            CS_High();

            if(mcp->spi_iletildi == HAL_OK && mcp->spi_alindi == HAL_OK)
            {
                mcp->spi_tx_hata = false;
                mcp->spi_rx_hata = false;
            }
        }
    }

    return rx;
}


void CS_Low()
{

	HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, GPIO_PIN_RESET);
}

void CS_High()
{
	HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, GPIO_PIN_SET);
}




void mcp_Reset(mcp_t *mcp)
{

	uint8_t adres = 0xC0;

	CS_Low();
	HAL_SPI_Transmit(mcp->hspi, &adres, 1, 100);
	CS_High();

}

uint8_t hata_control(mcp_t *mcp)
{

	return 0;
}


uint8_t config_settings(mcp_t *mcp)
{
	mod_select(mcp, config_mode);

	uint8_t config_oku = mcp2515_read_reg(mcp, CANSTAT);

	if(config_oku & 0x80)
	{
		return 1;
	}
	else
	{
		return 0;
	}


}

uint8_t bit_Config(mcp_t *mcp, CNF_speed speed)
{
	uint8_t _adres;
	uint8_t flag = config_settings(mcp);
	uint8_t control;

	if(flag != 1)
	{
		return 0;
	}

	switch (speed)
	{
		case low_speed_125kb:

			_adres = CNF1;
			mcp2515_write_reg(mcp, _adres, 0x01);
			control = mcp2515_read_reg(mcp, _adres);

			if(control != 0x01)
			{
				mcp->cnf1_hata = 1;
				return 0;
			}

			_adres = CNF2;

			mcp2515_write_reg(mcp, _adres, 0xB1);

			control = mcp2515_read_reg(mcp, _adres);

			if(control != 0xB1)
			{
				mcp->cnf2_hata = 1;
				return 0;
			}
			mcp->CNF2_control_Rapor = control;

			_adres = CNF3;
			mcp2515_write_reg(mcp, _adres, 0x05);
			control = mcp2515_read_reg(mcp, _adres);

			if(control != 0x05)
			{
				mcp->cnf3_hata = 1;
				return 0;
			}
			break;

		case med_speed_250kb:
			_adres = CNF1;
			mcp2515_write_reg(mcp, _adres, 0x01);
			control = mcp2515_read_reg(mcp, _adres);

			if(control != 0x01)
			{
				mcp->cnf1_hata = 1;
				return 0;
			}


			_adres = CNF2;
			mcp2515_write_reg(mcp, _adres, 0x90);

			control = mcp2515_read_reg(mcp, _adres);



			if(control != 0x90)
			{
				mcp->cnf2_hata = 1;
				return 0;
			}

			mcp->CNF2_control_Rapor = control;

			_adres = CNF3;
			mcp2515_write_reg(mcp, _adres, 0x02);
			control = mcp2515_read_reg(mcp, _adres);

			if(control != 0x02)
			{
				mcp->cnf3_hata = 1;
				return 0;
			}
			break;

		case high_speed_500kb:
			_adres = CNF1;
			mcp2515_write_reg(mcp, _adres, 0x00);

			control = mcp2515_read_reg(mcp, _adres);

			if(control != 0x00)
			{
				mcp->cnf1_hata = 1;
				return 0;
			}

			_adres = CNF2;

			mcp2515_write_reg(mcp, _adres, 0x90);

			control = mcp2515_read_reg(mcp, _adres);


			if(control != 0x90)
			{
				mcp->cnf2_hata = 1;
				return 0;
			}
			mcp->CNF2_control_Rapor = control;
			_adres = CNF3;
			mcp2515_write_reg(mcp, _adres, 0x02);
			control = mcp2515_read_reg(mcp, _adres);

			if(control != 0x02)
			{
				mcp->cnf3_hata = 1;
				return 0;
			}
			break;

		default:
			break;
	}

	return 1;

}


uint8_t mod_select(mcp_t *mcp, mod_t mod)
{

	mcp2515_write_reg(mcp, CANCTRL, mod);

	uint32_t ilk_zaman = HAL_GetTick();

	while (HAL_GetTick() - ilk_zaman < 10)
	{
		mcp->mod_settings = mcp2515_read_reg(mcp, CANSTAT) & 0xE0;

		if (mcp->mod_settings == mod)
		{
			return 1;
		}
	}
	return 0;

}


void mcp_filter_setting(mcp_t *mcp, filter_t filter_mod)
{
	config_settings(mcp);

	mcp2515_write_reg(mcp, RXB0CTRL, filter_mod);

	uint32_t ilk_zaman = HAL_GetTick();

	while (HAL_GetTick() - ilk_zaman < 10)
	{
		mcp->mod_settings = mcp2515_read_reg(mcp, CANSTAT) & 0xE0;

		if (mcp->mod_settings == 0x80)
		{
			break;
		}
	}

	/// tüm maskeleri kapattık
	mcp2515_write_reg(mcp, 0x01, 0x00);
	mcp2515_write_reg(mcp, 0x05, 0x00);
	mcp2515_write_reg(mcp, 0x09, 0x00);
	mcp2515_write_reg(mcp, 0x11, 0x00);
	mcp2515_write_reg(mcp, 0x15, 0x00);
	mcp2515_write_reg(mcp, 0x19, 0x00);



}


uint8_t baglanti_control(mcp_t *mcp)
{
	uint8_t okuma_bozuk = 0;

	mcp->miso_hata = 0;
	mcp->mosi_hata = 0;
	mcp->baglanti_hatasi = 0;

	mod_select(mcp, config_mode);

	mcp2515_write_reg(mcp, CNF1, 0x55);
	if(mcp2515_read_reg(mcp, CNF1) != 0x55)
		okuma_bozuk = 1;

	mcp2515_write_reg(mcp, CNF1, 0xAA);
	if(mcp2515_read_reg(mcp, CNF1) != 0xAA)
		okuma_bozuk = 1;

	if(okuma_bozuk == 0)
		return 1;

	mcp->baglanti_hatasi = 1;

	if(HAL_GPIO_ReadPin(Control_Pin_GPIO_Port, Control_Pin_Pin) == GPIO_PIN_RESET)
		return 0;

	mcp2515_write_reg(mcp, CANINTE, 0x04);
	mcp2515_write_reg(mcp, CANINTF, 0x04);

	if(HAL_GPIO_ReadPin(Control_Pin_GPIO_Port, Control_Pin_Pin) == GPIO_PIN_RESET)
		mcp->miso_hata = 1;
	else
		mcp->mosi_hata = 1;

	mcp2515_write_reg(mcp, CANINTE, 0x00);
	mcp2515_write_reg(mcp, CANINTF, 0x00);

	return 0;
}


uint8_t mcp_send_message(mcp_t *mcp, uint16_t id, uint8_t *message, uint8_t lengt)
{
	mcp->mesaj_iletildi = 0;
	uint8_t veri_var_mi = mcp2515_read_reg(mcp, TXB0CTRL);

	if((veri_var_mi & 0x08))
	{
		mcp->tx_mesaj_var = 1;
		return 0;
	}
	else
	{
		mcp->tx_mesaj_var = 0;
	}

	veri_var_mi = mcp2515_read_reg(mcp, CANINTF);
	veri_var_mi = veri_var_mi & 0xFB;
	mcp2515_write_reg(mcp, CANINTF, veri_var_mi);


	if(lengt > 8)
		lengt = 8;

	//11 bitlik id adresini verdik
	mcp2515_write_reg(mcp, TXB0SIDH, (uint8_t)(id >> 3));
	mcp2515_write_reg(mcp, TXB0SIDL, (uint8_t)((id & 0x07) << 5));


	// uzunluk bilgisini verdik
	mcp2515_write_reg(mcp, TXB0DLC, lengt);

	for(int i = 0; i < lengt; i++)
		mcp2515_write_reg(mcp, TXB0Dm + i, message[i]);

	mcp2515_write_reg(mcp, TXB0CTRL, 0x08);



	uint32_t ilk_zaman = HAL_GetTick();

	while(1)
	{
		veri_var_mi = mcp2515_read_reg(mcp, TXB0CTRL);

		if((veri_var_mi & 0x10))
		{
			mcp->iletim_error = 1;
		}
		else
		{
			mcp->iletim_error = 0;
		}

		if((veri_var_mi & 0x20))
		{
			mcp->oncelik_kaybi = 1;
		}
		else
		{
			mcp->oncelik_kaybi = 0;
		}

		if(((veri_var_mi & 0x08) == 0) && ((mcp2515_read_reg(mcp, CANINTF) & 0x04) != 0))
		{
			// mesaj iletilirse buraya girecek
			mcp->mesaj_iletildi = true;
			return 1;
		}

		if(HAL_GetTick() - ilk_zaman >= 5)
		{
			break;
		}


		mcp->iletim_Hata_syac = mcp2515_read_reg(mcp, iletim_hata_sayac_reg);

	}

	mcp2515_write_reg(mcp, TXB0CTRL, 0x00);
	return 0;

}


uint8_t mcp_receive_message(mcp_t *mcp)
{

	uint8_t read_Registar = mcp2515_read_reg(mcp, CANINTF);
	uint8_t okunacak_adres;
	uint8_t gelen_mesaj[13] = {0};
	if((read_Registar & 0x01))
	{
		okunacak_adres = READ_RXB0;
		mcp->RX0_mesaj_var = 1;
		mcp->RX1_mesaj_Var = 0;

	}
	else if(read_Registar & 0x02)
	{
		mcp->RX0_mesaj_var = 0;
		okunacak_adres = READ_RXB1;
		mcp->RX1_mesaj_Var = 1;

	}
	else
	{
		mcp->RX1_mesaj_Var = 0;
		mcp->RX0_mesaj_var = 0;
		mcp->mesaj_yok = 1;
		return 0;
	}
	mcp->mesaj_yok = 0;
	CS_Low();
	HAL_StatusTypeDef a = HAL_SPI_Transmit(mcp->hspi, &okunacak_adres, 1, 100);
	HAL_StatusTypeDef b = HAL_SPI_Receive(mcp->hspi, gelen_mesaj, 13, 100);
	CS_High();

	if(a != HAL_OK || b != HAL_OK)
	{
	    mcp->spi_rx_hata = true;
	    return 0;
	}

	mcp->receive_id =  ((uint16_t)gelen_mesaj[0] << 3 | gelen_mesaj[1] >> 5);
	//mcp->gelen_mesaj[2] ve [3] atlıyoruz cünkü extened id için o kısım ve kullanmadıgım için rastgele degere var orada

	mcp->receive_lenght = gelen_mesaj[4] & 0x0f;

	if (mcp->receive_lenght > 8)
		mcp->receive_lenght = 8;

	for (uint8_t i = 0; i < mcp->receive_lenght; i++)
		mcp->receive_data[i] = gelen_mesaj[5 + i];

	return 1;

}




uint8_t saglik_control(mcp_t *mcp)
{



	uint8_t saglik_Rapor = mcp2515_read_reg(mcp, CANSTAT);

	uint8_t saglik_rapor_2 = mcp2515_read_reg(mcp, CNF2);

	if(saglik_Rapor != mcp->saglik_control_mod || saglik_rapor_2 != mcp->CNF2_control_Rapor)
	{
		mcp2515_init(mcp, 	mcp->saglik_control_mod, mcp->saglik_control_cnf, mcp->filter_control);
		mcp->saglik_kontrol_Gecti = 0;
		mcp->saglik_kontrol_kaldi = 1;
		return 0;
	}
	else
	{
		mcp->saglik_kontrol_Gecti = 1;
		mcp->saglik_kontrol_kaldi = 0;
		return 1;
	}

}
































