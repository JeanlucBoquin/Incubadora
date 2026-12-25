#include "characterLCD.h"
#include "include_define_obj.h"

void setup() {
  pinMode(BTN_NEXT, INPUT);
  pinMode(BTN_PREVIOUS, INPUT);
  pinMode(modoAutomatico, INPUT);
  pinMode(inputSignalOptoAcoplador, INPUT);
  pinMode(giroDerecha, OUTPUT);
  pinMode(giroIzquierda, OUTPUT);
  pinMode(outputRelay, OUTPUT);

  // El pin 10 es el SS del UNO: debe ser salida antes de iniciar SPI,
  // de lo contrario SPI.begin() lo pone en HIGH y habilita el motor.
  digitalWrite(controlGiroPwm, LOW);
  pinMode(controlGiroPwm, OUTPUT);

  digitalWrite(outputRelay, HIGH);
  digitalWrite(giroIzquierda, LOW); // Estado bajo permanente, solo gira en una direccion.
  
  Serial.begin(9600);
  wdt_enable(WDTO_2S);

  Wire.begin();
  Wire.setWireTimeout(25000, true);

  // rtc.begin();
  lcd.init();

  Serial.println("Iniciando...");
  // Ambos sensores comparten el bus: ninguno debe estar seleccionado antes de iniciarlos
  digitalWrite(BME_PRINCIPAL_CS, HIGH);
  pinMode(BME_PRINCIPAL_CS, OUTPUT);
  digitalWrite(BME_SECUNDARIO_CS, HIGH);
  pinMode(BME_SECUNDARIO_CS, OUTPUT);

	if (!bmePrincipal.begin()) {  // SPI: no lleva dirección
		Serial.println("Could not find a valid BME280 bmePrincipal sensor, check wiring!");
		while (1);
	}

  // El secundario es solo informativo: si no responde, el sistema sigue funcionando
  bmeSecundarioOk = bmeSecundario.begin();
  if (!bmeSecundarioOk) {
    Serial.println("Could not find a valid BME280 bmeSecundario sensor, check wiring!");
  }

  lcd.backlight();
  lcd.createChar(0, simbolo_grados);
  lcd.createChar(1, gota);
  lcd.createChar(2, termometro);

  // fsm_subsis_menus.add_transition(&state_to_transition_from, &state_to_transition_to, &trigger, &func_on_transition)
  fsm_subsis_menus.add_transition(&state_a_subsis_menus, &state_b_subsis_menus, BUTTON_EVENT_NEXT, nullptr);
  fsm_subsis_menus.add_transition(&state_b_subsis_menus, &state_c_subsis_menus, BUTTON_EVENT_NEXT, nullptr);
  fsm_subsis_menus.add_transition(&state_c_subsis_menus, &state_a_subsis_menus, BUTTON_EVENT_NEXT, nullptr);

  fsm_subsis_menus.add_transition(&state_a_subsis_menus, &state_c_subsis_menus, BUTTON_EVENT_PREVIOUS, nullptr);
  fsm_subsis_menus.add_transition(&state_b_subsis_menus, &state_a_subsis_menus, BUTTON_EVENT_PREVIOUS, nullptr);
  fsm_subsis_menus.add_transition(&state_c_subsis_menus, &state_b_subsis_menus, BUTTON_EVENT_PREVIOUS, nullptr);

  fsm_subsis_mov.add_transition(&state_a_subsis_mov, &state_b_subsis_mov, TIEMPO_SIG_ROTACION, nullptr);
  fsm_subsis_mov.add_transition(&state_b_subsis_mov, &state_a_subsis_mov, ROTACIONES_FINALIZADAS, nullptr);

  fsm_subsis_temp.add_transition(&state_a_subsis_temp, &state_b_subsis_temp, AUME_TEMP, nullptr);
  fsm_subsis_temp.add_transition(&state_b_subsis_temp, &state_a_subsis_temp, DISM_TEMP, nullptr);
  
  fsm_subsis_temp.add_transition(&state_a_subsis_temp, &state_c_subsis_temp, TEMP_ALERTA, nullptr);
  fsm_subsis_temp.add_transition(&state_b_subsis_temp, &state_c_subsis_temp, TEMP_ALERTA, nullptr);
  fsm_subsis_temp.add_transition(&state_c_subsis_temp, &state_a_subsis_temp, REST_TEMP, nullptr);
}

void loop() {
  static bool banderaClearControlManual = true;
  
  if(digitalRead(modoAutomatico) == true){
    fsm_subsis_menus.run_machine();
    // fsm_subsis_mov.run_machine();
    fsm_subsis_temp.run_machine();
    banderaClearControlManual = true;
    tiempoSubsistemaControlTemperatura = millis();
    // Serial.println("Auto");
  }
  else{
    // Serial.println("Manu");
    if(banderaClearControlManual == true ) {
      lcd.clear();
      banderaClearControlManual = false;
    }

    lcd.setCursor(0, 0);
    lcd.print("Focos: ");

    if(digitalRead(outputRelay) == false){
      lcd.print("ON ");
    }else{
      lcd.print("OFF");  
    }

    lcd.setCursor(0, 1);
    lcd.print("Motor: ");
    if(digitalRead(giroDerecha) == true){
      lcd.print("ON ");
    }else{
      lcd.print("OFF");  
    }

    button_manual_focos();
    button_manual_motor();
    protegerFocoManual();
    tiempoSubsistemaControlTemperatura = millis();
  }
  if(millis() - tiempoSubsistemaControlTemperatura < 1000 && !isnan(tBMEPrincipal) && tBMEPrincipal < 40){
    // Serial.println("Entro a reset");
    wdt_reset();
  }
}

