#include <Wire.h>
#include <RTClib.h>

RTC_DS3231 rtc;      // Para DS1307 usa: RTC_DS1307 rtc;

const char* dias[] = {"Domingo", "Lunes", "Martes", "Miercoles",
                      "Jueves", "Viernes", "Sabado"};

void setup() {
  Serial.begin(9600);

  if (!rtc.begin()) {
    Serial.println("No se encuentra el RTC. Revisa las conexiones.");
    while (true);
  }

  // OPCIÓN 1: fecha y hora de la PC al compilar
  rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));

  // OPCIÓN 2: manual (año, mes, día, hora, minuto, segundo)
  // rtc.adjust(DateTime(2026, 12, 17, 15, 30, 0));

  Serial.println("RTC configurado.");
}

void loop() {
  DateTime ahora = rtc.now();

  char texto[25];
  snprintf(texto, sizeof(texto), "%02d/%02d/%04d %02d:%02d:%02d",
           ahora.day(), ahora.month(), ahora.year(),
           ahora.hour(), ahora.minute(), ahora.second());

  Serial.print(dias[ahora.dayOfTheWeek()]);
  Serial.print(" ");
  Serial.println(texto);

  delay(1000);
}