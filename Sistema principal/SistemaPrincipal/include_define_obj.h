#ifndef INCLUDE_DEFINE_OBJ_H
#define INCLUDE_DEFINE_OBJ_H

  #include <avr/wdt.h>   // Librería del watchdog
  #include <Wire.h>
  #include <SPI.h>
  #include <Fsm.h>
  #include <RTClib.h>
  #include <LiquidCrystal_I2C.h>
  #include <Adafruit_Sensor.h>
  #include <Adafruit_BME280.h>

  #define SEALEVELPRESSURE_HPA (1013.25)
  
  #define inputSignalOptoAcoplador 3
  
  #define controlGiroPwm 10
  #define giroDerecha 9
  #define giroIzquierda 8
  #define velocidadPwm 220
  
  #define outputRelay 7  // LOW en foco encendido, HIGH foco apagado
  #define modoAutomatico 6
  
  #define BTN_NEXT 5
  #define BTN_PREVIOUS 4

  // BME280 por SPI de hardware (UNO): SCK = 13, MISO (SDO) = 12, MOSI (SDA) = 11
  #define BME_PRINCIPAL_CS A0
  #define BME_SECUNDARIO_CS A1

  // ############################ Definicion de variables #######################
  enum Trigger{
      BUTTON_EVENT_NEXT,      // equivalente #define BUTTON_EVENT_NEXT 12
      BUTTON_EVENT_PREVIOUS,  // equivalente #define BUTTON_EVENT_PREVIOUS 11
      TIEMPO_SIG_ROTACION,    // Tres rotaciones cada 4 horas
      ROTACIONES_FINALIZADAS,  // Flinaliza el ciclo de tres rotaciones cada 4 horas
      AUME_TEMP,      // equivalente #define BUTTON_EVENT_NEXT 12
      DISM_TEMP,
      TEMP_ALERTA,
      REST_TEMP
  };

  extern Adafruit_BME280 bmePrincipal;
  extern Adafruit_BME280 bmeSecundario;
  extern LiquidCrystal_I2C lcd;
  extern RTC_DS3231 rtc;

  extern long tiempoSubsistemaControlTemperatura;
  extern long tiempoLecturaBoton;
  extern int contDeGiros;
  extern long tiempooSiguienteRotacion; //Atender
  extern long tiempooLectura;           //Atender
  extern bool cambioEstado;
  extern bool enPosicion;

  extern float tBMEPrincipal;
  extern float hBMEProncipal;
  extern float tBMESecundario;
  extern float hBMESecundario;
  extern bool bmeSecundarioOk;

  extern int rotacionesRealizadas;

  // ############################ Prototipos de metodos #########################
  void on_a_state_subsis_menus();
  void in_a_state_subsis_menus();
  void on_b_state_subsis_menus();
  void in_b_state_subsis_menus();
  void on_c_state_subsis_menus();
  void in_c_state_subsis_menus();
  void check_button_next();
  void check_button_previous();
  void mostrarFechaLcd();

  void on_a_state_subsis_mov();
  void a_in_state_subsis_mov();
  void on_b_state_subsis_mov();
  void b_in_state_subsis_mov();

  void on_a_state_subsis_temp();
  void in_a_state_subsis_temp();
  void on_b_state_subsis_temp();
  void in_b_state_subsis_temp();
  void on_c_state_subsis_temp();
  void in_c_state_subsis_temp();

  void button_manual_focos();
  void button_manual_motor();

  void leerSensorPrincipal();
  void obtenerDatosTemperaturaHumedad();
  void protegerFocoManual();

// ############################ Configuracion de FSM ##########################
// State state(&func_on_enter_state, &func_in_state, &func_on_exit_state)
  extern State state_a_subsis_menus;
  extern State state_b_subsis_menus;
  extern State state_c_subsis_menus;
  extern Fsm fsm_subsis_menus;

  extern State state_a_subsis_mov;
  extern State state_b_subsis_mov;
  extern Fsm fsm_subsis_mov;

  extern State state_a_subsis_temp;
  extern State state_b_subsis_temp;
  extern State state_c_subsis_temp;
  extern Fsm fsm_subsis_temp;

#endif