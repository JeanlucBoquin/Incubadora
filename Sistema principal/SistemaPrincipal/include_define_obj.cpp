#include "include_define_obj.h"

Adafruit_BME280 bmePrincipal(BME_PRINCIPAL_CS);  // SPI por hardware
Adafruit_BME280 bmeSecundario(BME_SECUNDARIO_CS);  // SPI por hardware
LiquidCrystal_I2C lcd(0x27,20,4);
// LiquidCrystal_I2C lcd(0x27,16,2);
RTC_DS3231 rtc;

long tiempoSubsistemaControlTemperatura = 0;
long tiempoLecturaBoton = 0;
int  contDeGiros = 0;
long tiempooSiguienteRotacion = 0; //Se utiliza para definir cada cuanto se realiza una rotacion, evaluar si se puede hacer de otra manera
long tiempooLectura = 0;
bool cambioEstado = false;
bool enPosicion = false;

float tBMEPrincipal = 0;
float hBMEProncipal = 0;
float tBMESecundario = NAN;  // Si el sensor no responde, la pantalla muestra "nan"
float hBMESecundario = NAN;
bool bmeSecundarioOk = false;  // true si el sensor secundario respondió al arrancar

int rotacionesRealizadas = 0;

State state_a_subsis_menus(&on_a_state_subsis_menus, &in_a_state_subsis_menus, nullptr);
State state_b_subsis_menus(&on_b_state_subsis_menus, &in_b_state_subsis_menus, nullptr);
State state_c_subsis_menus(&on_c_state_subsis_menus, &in_c_state_subsis_menus, nullptr);
Fsm fsm_subsis_menus(&state_a_subsis_menus);

State state_a_subsis_mov(&on_a_state_subsis_mov, &a_in_state_subsis_mov, nullptr);
State state_b_subsis_mov(&on_b_state_subsis_mov, &b_in_state_subsis_mov, nullptr);
Fsm fsm_subsis_mov(&state_a_subsis_mov);

State state_a_subsis_temp(&on_a_state_subsis_temp, &in_a_state_subsis_temp, nullptr);
State state_b_subsis_temp(&on_b_state_subsis_temp, &in_b_state_subsis_temp, nullptr);
State state_c_subsis_temp(&on_c_state_subsis_temp, &in_c_state_subsis_temp, nullptr);
Fsm fsm_subsis_temp(&state_a_subsis_temp);