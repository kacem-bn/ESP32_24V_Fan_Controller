// Host test for sensor_sht40.h  (g++ -std=c++11 -Wall -Wextra -I../fan_controller test_sht40.cpp -o /tmp/test_sht40 && /tmp/test_sht40)
#include <cstdio>
#include <cmath>
#include "sensor_sht40.h"
static int fails=0, checks=0;
#define CHECK(c) do{ ++checks; if(!(c)){ ++fails; std::printf("FAIL line %d: %s\n",__LINE__,#c);} }while(0)
static void mk(uint8_t f[6], uint16_t st, uint16_t sr){
  f[0]=st>>8; f[1]=st&0xFF; f[2]=sht40::crc8(f,2);
  f[3]=sr>>8; f[4]=sr&0xFF; f[5]=sht40::crc8(f+3,2);
}
int main(){
  const uint8_t v[2]={0xBE,0xEF};
  CHECK(sht40::crc8(v,2)==0x92);                 // datasheet test vector [G]
  uint8_t f[6];
  mk(f,26214,29360);                              // about 25.0 C, 50.0 %RH
  sht40::Reading r=sht40::decode(f);
  CHECK(r.valid); CHECK(std::fabs(r.temperatureC-25.0f)<0.01f); CHECK(std::fabs(r.humidityRH-50.0f)<0.01f);
  CHECK(r.temperature_x10==250); CHECK(r.humidity_x10==500);
  mk(f,0,0); r=sht40::decode(f);
  CHECK(r.valid); CHECK(std::fabs(r.temperatureC+45.0f)<1e-4f); CHECK(r.humidityRH==0.0f); CHECK(r.temperature_x10==-450);
  mk(f,65535,65535); r=sht40::decode(f);
  CHECK(r.valid); CHECK(std::fabs(r.temperatureC-130.0f)<1e-3f); CHECK(r.humidityRH==100.0f);
  mk(f,26214,29360); f[2]^=0x01; r=sht40::decode(f); CHECK(!r.valid);   // bad temperature CRC
  mk(f,26214,29360); f[5]^=0x80; r=sht40::decode(f); CHECK(!r.valid);   // bad humidity CRC
  mk(f,26214,29360); f[1]^=0x10; r=sht40::decode(f); CHECK(!r.valid);   // data corrupted
  mk(f,0x8000,0x8000); r=sht40::decode(f);                              // mid scale
  CHECK(r.valid); CHECK(std::fabs(r.temperatureC-42.5f)<0.01f); CHECK(std::fabs(r.humidityRH-56.5f)<0.01f);
  // v2: failure classes
  mk(f,26214,29360); f[2]^=0x01; r=sht40::decode(f); CHECK(!r.valid); CHECK(r.status==sht40::STATUS_CRC);
  mk(f,26214,29360); r=sht40::decode(f); CHECK(r.valid); CHECK(r.status==sht40::STATUS_OK);
  r=sht40::invalidReading(); CHECK(!r.valid); CHECK(r.status==sht40::STATUS_BUS);
  CHECK(sht40::ADDRESS==0x44); CHECK(sht40::CMD_MEASURE_HIGH==0xFD); CHECK(sht40::MEASURE_WAIT_MS>=9);
  std::printf("%d checks, %d failures\n",checks,fails);
  return fails?1:0;
}
