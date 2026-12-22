#include <driver/spi_slave.h>
static uint8_t tx[4]={0x5a,1,0,0},rx[4];
void setup(){
  Serial.begin(115200);
  spi_bus_config_t bus={};
  bus.mosi_io_num=23;bus.miso_io_num=19;bus.sclk_io_num=18;
  bus.quadwp_io_num=-1;bus.quadhd_io_num=-1;
  spi_slave_interface_config_t dev={};
  dev.spics_io_num=27;dev.mode=0;dev.queue_size=1;
  if(spi_slave_initialize(SPI3_HOST,&bus,&dev,SPI_DMA_DISABLED)!=ESP_OK){
    Serial.println("SPI setup failed");for(;;)delay(500);
  }
  Serial.println("ready");
}
void loop(){
  spi_slave_transaction_t t={};
  t.length=32;t.tx_buffer=tx;t.rx_buffer=rx;
  if(spi_slave_transmit(SPI3_HOST,&t,portMAX_DELAY)==ESP_OK &&
     t.trans_len==32 && rx[0]==0xa5){Serial.println(rx[1]);tx[1]++;}
  else Serial.println("frame error");
}
