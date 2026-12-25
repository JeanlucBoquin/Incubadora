#include "include_define_obj.h"

#define temperaturaMin 37.50
#define temperaturaMax 37.78
#define temperaturaAler 38.50

// Fuera de este rango la lectura se considera un fallo del sensor
#define temperaturaValidaMin 5.0
#define temperaturaValidaMax 60.0

// ================================== SUBSISTEMA DE CONTROL DE PANTALLAS ========================================
void on_a_state_subsis_menus(){
  lcd.clear();
};

void in_a_state_subsis_menus(){
  static long tiempoLecturaBME = millis();

  if(millis() - tiempoLecturaBME > 250){
    lcd.setCursor(0, 0 );
    lcd.print("Hume. bme1: ");
    lcd.print(hBMEProncipal);
    lcd.print(" ");
    lcd.write(byte (1));
    
    lcd.setCursor(0, 1);
    lcd.print("Temp. bme1: ");
    lcd.print(tBMEPrincipal);
    lcd.print(" ");
    lcd.write(byte (2));

    lcd.setCursor(0, 2 );
    lcd.print("Hume. bme2: ");
    lcd.print(hBMESecundario);
    lcd.print(" ");
    lcd.write(byte (1));
    
    lcd.setCursor(0, 3);
    lcd.print("Temp. bme2: ");
    lcd.print(tBMESecundario);
    lcd.print(" ");
    lcd.write(byte (2));
    
    tiempoLecturaBME = millis();
  }
  check_button_next();
  check_button_previous();
}

void on_b_state_subsis_menus(){
  lcd.clear();
  mostrarFechaLcd();
};

void in_b_state_subsis_menus(){
  static long tiempoEsperaImpresionFecha = millis();
  static long calculoSiguienRotacion = 0;

  if(millis() - tiempoEsperaImpresionFecha > 1000){
    mostrarFechaLcd();
    tiempoEsperaImpresionFecha = millis();

    lcd.setCursor(0, 2);
    lcd.print("Rotaciones.: ");
    lcd.print(rotacionesRealizadas);
    
    if(contDeGiros == 0){
      
      lcd.setCursor(0, 3);
      lcd.print("Rotacion en: ");
      lcd.setCursor(13, 3);
      lcd.print("  ");
      lcd.setCursor(13, 3);
      // calculoSiguienRotacion = 10 - (millis() - tiempooSiguienteRotacion)/1000;
      // lcd.print(calculoSiguienRotacion);
    }else{
      lcd.setCursor(0, 3);
      lcd.print("Rotacion en: ");
      lcd.setCursor(13, 3);
      lcd.print("  ");
      lcd.setCursor(13, 3);
      calculoSiguienRotacion = 0;
      lcd.print(calculoSiguienRotacion);
    }
  }



  check_button_next();
  check_button_previous();
}

void on_c_state_subsis_menus(){
  lcd.clear();
};

void in_c_state_subsis_menus(){
  // Rotaciones
  // SiguienteRotacion
  // Rango de horas de rotacion
  lcd.setCursor(0, 0);
  lcd.print("Hola mundo");
  check_button_next();
  check_button_previous();
}

void check_button_next(){
  static bool flancoAscendente = false;

  if(millis() - tiempoLecturaBoton > 120){
    if(digitalRead(BTN_NEXT) == 0 && flancoAscendente == false ){
      if(flancoAscendente == false){
        Serial.println("button_pressed");
        fsm_subsis_menus.trigger(BUTTON_EVENT_NEXT);
      }
      flancoAscendente = true;
    }

    if(digitalRead(BTN_NEXT) == 1 && flancoAscendente == true){
      flancoAscendente = false;
      tiempoLecturaBoton = millis();
    }
  }
}

void check_button_previous(){
  static bool flancoAscendente = false;

  if(millis() - tiempoLecturaBoton > 120){
    if( digitalRead(BTN_PREVIOUS) == 0 && flancoAscendente == false ){
      if(flancoAscendente == false){
        Serial.println("button_pressed");
        fsm_subsis_menus.trigger(BUTTON_EVENT_PREVIOUS);
      }
      flancoAscendente = true;
    }

    if(digitalRead(BTN_PREVIOUS) == 1 && flancoAscendente == true){
      flancoAscendente = false;
      tiempoLecturaBoton = millis();
    }
  }
}

void mostrarFechaLcd(){
  static String fecha;
  static char hora[9];

  DateTime now = rtc.now();
  fecha = String(now.day()) + "/" + String(now.month()) + "/" + String(now.year());
  sprintf(hora, "%02d:%02d:%02d",now.hour(), now.minute(), now.second());

  lcd.setCursor(0, 0);
  lcd.print("Fecha: ");
  lcd.print(fecha);
  lcd.setCursor(0, 1);
  lcd.print("Hora.: ");
  lcd.print(hora);
}
// ===============================================================================================================


// ================================== SUBSISTEMA DE CONTROL DE MOVIMIENTO ========================================

void on_a_state_subsis_mov(){
  digitalWrite(giroDerecha, HIGH); //Activar giro en un sentido, y la velocidad es controlada por controlGiroPwm
  tiempooSiguienteRotacion = millis();
  enPosicion = false;
}

void a_in_state_subsis_mov(){
  static long tiempoActivoDeFrenadoEstadoA = 0;
  //Para realizar los giros 7am a 4pm
  
  DateTime now = rtc.now();
  //Optocoplador con interrupcion (Tapado) manda 1, sin interrupcion manda 0
  if(digitalRead(inputSignalOptoAcoplador) == 1){
    analogWrite(controlGiroPwm, velocidadPwm);
    enPosicion = false;
    tiempoActivoDeFrenadoEstadoA = millis();
  }else{
    digitalWrite(giroDerecha, LOW); //Frenar magnetico
    if(millis() - tiempoActivoDeFrenadoEstadoA > 100){
      digitalWrite(controlGiroPwm, 0);
      enPosicion = true;
    }
  }

  // if(millis() - tiempooSiguienteRotacion > 14400000 && enPosicion == true && (now.hour() >= 7 && now.hour() <= 16)){ // 4 horas
  // if(millis() - tiempooSiguienteRotacion > 13630000 && enPosicion == true && (now.hour() >= 7 && now.hour() <= 16)){ // 41.5 horas
  if(millis() - tiempooSiguienteRotacion > 10000 && enPosicion == true){ // 30 min
    fsm_subsis_mov.trigger(TIEMPO_SIG_ROTACION);
  }
  
}

void on_b_state_subsis_mov(){
  contDeGiros = 0;
  cambioEstado = false;
  digitalWrite(giroDerecha, HIGH);
  analogWrite(controlGiroPwm, velocidadPwm);
}

void b_in_state_subsis_mov(){
  static long tiempoActivoDeFrenadoEstadoB = 0;
  static bool inputOpto = false;

  inputOpto = digitalRead(inputSignalOptoAcoplador);
  if(contDeGiros < 3){
    if( inputOpto == 1){
      cambioEstado = true;
    }

    if(inputOpto == 0 && cambioEstado == true){
      cambioEstado = false;
      contDeGiros += 1;
      tiempoActivoDeFrenadoEstadoB = millis(); //tiempo de frenado
    }
  }

  if(contDeGiros >= 3){
    digitalWrite(giroDerecha, LOW); //Frenar magnetico
    if(millis() - tiempoActivoDeFrenadoEstadoB > 100){
      rotacionesRealizadas += 1;
      digitalWrite(controlGiroPwm, 0);
      contDeGiros = 0;
      fsm_subsis_mov.trigger(ROTACIONES_FINALIZADAS);
    }
  }
}
// ===============================================================================================================


// ================================== SUBSISTEMA DE CONTROL DE TEMPERATURA ========================================

void on_a_state_subsis_temp(){
  digitalWrite(outputRelay, HIGH);  // Apagar foco
  leerSensorPrincipal();
}

void in_a_state_subsis_temp(){
  obtenerDatosTemperaturaHumedad();
  digitalWrite(outputRelay, HIGH);  // Mantener foco apagado

  if(tBMEPrincipal >= temperaturaAler){
    fsm_subsis_temp.trigger(TEMP_ALERTA); 
  }

  if(tBMEPrincipal <= temperaturaMin){
    fsm_subsis_temp.trigger(AUME_TEMP);
  }
}

void on_b_state_subsis_temp(){
  digitalWrite(outputRelay, LOW); //Encender foco
  leerSensorPrincipal();
}

void in_b_state_subsis_temp(){
  obtenerDatosTemperaturaHumedad();
  digitalWrite(outputRelay, isnan(tBMEPrincipal) ? HIGH : LOW);  // Encendido solo con lectura válida

  if(tBMEPrincipal >= temperaturaAler){
    fsm_subsis_temp.trigger(TEMP_ALERTA); 
  }

  if(tBMEPrincipal >= temperaturaMax){
    fsm_subsis_temp.trigger(DISM_TEMP);
  }
}

void on_c_state_subsis_temp(){
  digitalWrite(outputRelay, HIGH);  // Apagar foco
  leerSensorPrincipal();
}

void in_c_state_subsis_temp(){
  obtenerDatosTemperaturaHumedad();
  digitalWrite(outputRelay, HIGH);  // Mantener foco apagado
  if(tBMEPrincipal <= temperaturaMin){
    fsm_subsis_temp.trigger(REST_TEMP);
  }
}
// ===============================================================================================================


// ======================================= FUNCIONES DE CONTROL MANUAL ============================================
void button_manual_focos(){
  static bool flancoAscendente = false;

  if(millis() - tiempoLecturaBoton > 150){
    if(digitalRead(BTN_NEXT) == 0 && flancoAscendente == false ){
      digitalWrite(outputRelay, !digitalRead(outputRelay));
      flancoAscendente = true;
    }

    if(digitalRead(BTN_NEXT) == 1 && flancoAscendente == true){
      flancoAscendente = false;
      tiempoLecturaBoton = millis();
    }
  }
}

void button_manual_motor(){
  static bool flancoAscendente = false;

  if(millis() - tiempoLecturaBoton > 150){
    if( digitalRead(BTN_PREVIOUS) == 0 && flancoAscendente == false ){

      digitalWrite(giroDerecha, !digitalRead(giroDerecha));
      analogWrite(controlGiroPwm, digitalRead(giroDerecha) ? velocidadPwm : 0);
      flancoAscendente = true;
    }

    if(digitalRead(BTN_PREVIOUS) == 1 && flancoAscendente == true){
      flancoAscendente = false;
      tiempoLecturaBoton = millis();
    }
  }
}
// ===============================================================================================================


// ========================================== FUNCIONES ADICIONALES ==============================================
// Lee el BME280 principal. Si la lectura no es válida, apaga el foco y deja NAN:
// con NAN, loop() no alimenta el watchdog y la placa se reinicia a los 2 s.
void leerSensorPrincipal(){
  float t = bmePrincipal.readTemperature();
  float h = bmePrincipal.readHumidity();

  if(isnan(t) || isnan(h) || t < temperaturaValidaMin || t > temperaturaValidaMax){
    digitalWrite(outputRelay, HIGH);
    t = NAN;
    h = NAN;
  }
  tBMEPrincipal = t;
  hBMEProncipal = h;
}

// En modo manual: apaga el foco si hay temperatura de alerta o fallo del sensor
void protegerFocoManual(){
  obtenerDatosTemperaturaHumedad();
  if(isnan(tBMEPrincipal) || tBMEPrincipal >= temperaturaAler){
    digitalWrite(outputRelay, HIGH);
  }
}

void obtenerDatosTemperaturaHumedad(){
  static long tiempoLecturaTempHumBME = millis();

  if(millis() - tiempoLecturaTempHumBME > 500){
    leerSensorPrincipal();
    if(bmeSecundarioOk){
      tBMESecundario = bmeSecundario.readTemperature();
      hBMESecundario = bmeSecundario.readHumidity();
    }
    tiempoLecturaTempHumBME  = millis();
  }
}
// ===============================================================================================================