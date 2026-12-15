#include "pico/stdlib.h"

#define LEDPIN 25
#define R_BKW 26
#define R_FWR 27
#define L_BKW 16
#define L_FWR 17

#define TESTA 17
#define TESTB 17 

#define MASK(x) (1UL << (x))

void ms_delay(int ms){

   while(ms-- > 0){

      volatile int x = 500;
      while(x-- > 0){
         __asm__("nop");
      }
   }

}

void setup(){

   io_bank0_hw->io[16].ctrl = GPIO_FUNC_PWM << IO_BANK0_GPIO0_CTRL_FUNCSEL_LSB;
   io_bank0_hw->io[17].ctrl = GPIO_FUNC_PWM << IO_BANK0_GPIO0_CTRL_FUNCSEL_LSB;
   io_bank0_hw->io[26].ctrl = GPIO_FUNC_SIO << IO_BANK0_GPIO0_CTRL_FUNCSEL_LSB;
   io_bank0_hw->io[27].ctrl = GPIO_FUNC_SIO << IO_BANK0_GPIO0_CTRL_FUNCSEL_LSB;
   sio_hw->gpio_out = (1UL << 16);
   sio_hw->gpio_out = (1UL << 17);
   sio_hw->gpio_out = (1UL << 26);
   sio_hw->gpio_out = (1UL << 27);
   //sio_hw->gpio_oe_set = MASK(TESTA) | MASK(TESTB);

}

void loop(){
  
   sio_hw->gpio_set = MASK(TESTA) | MASK(TESTB);
   sio_hw->gpio_set = MASK(26);
   ms_delay(600);
   sio_hw->gpio_clr = MASK(TESTA) | MASK(TESTB);
   ms_delay(100);

}

void main(){

   //make sure file name is listed in add_executable
   //type cmake -S . -B build
   //type cmake --build build
   //type picotool load {-f} build/test.uf2

   //stdio_init_all();
   //connected are 26, 16 & 27, 17 to the H-bridge
   //26 & 16 form a pair
   //27 & 17 form a pair
   //
   setup();
   while(true) {loop();}



}
