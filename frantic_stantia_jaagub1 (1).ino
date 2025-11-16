// C++ code
//
#include <LiquidCrystal.h>

// Definición de pines
const int sensorTemp = A0;
const int ledVerde = 2;
const int ledAmarillo = 3;
const int ledRojo = 4;
const int buzzer = 5;

// Inicializar LCD con los pines correspondientes
LiquidCrystal lcd(7, 8, 9, 10, 11, 12);

// Variables
float temperatura;
float voltaje;
const float umbralAlerta = 30.0;
const float umbralPeligro = 40.0;

// Variables para el buzzer
bool buzzerActivo = false;
unsigned long tiempoBuzzer = 0;
const int intervaloBuzzer = 500; // 500ms para sonido intermitente

void setup() {
  // Configurar pines
  pinMode(ledVerde, OUTPUT);
  pinMode(ledAmarillo, OUTPUT);
  pinMode(ledRojo, OUTPUT);
  pinMode(buzzer, OUTPUT);
  
  // Inicializar LCD
  lcd.begin(16, 2);
  lcd.print("Sistema Control");
  lcd.setCursor(0, 1);
  lcd.print("  Temperatura  ");
  delay(2000);
  lcd.clear();
  
  // Estado inicial seguro
  lcd.print("Iniciando...");
  digitalWrite(ledVerde, HIGH);
  delay(1000);
  lcd.clear();
  
  // Inicializar comunicación serial
  Serial.begin(9600);
  Serial.println("Sistema de Control de Temperatura Iniciado");
}

void loop() {
  // Leer sensor de temperatura
  int lectura = analogRead(sensorTemp);
  voltaje = (lectura * 5.0) / 1024.0;
  temperatura = voltaje * 100;  // LM35: 10mV por °C
  
  // Mostrar en LCD
  mostrarEnLCD(temperatura);
  
  // Controlar LEDs y buzzer según temperatura
  controlarTemperatura(temperatura);
  
  // Enviar datos al monitor serial
  Serial.print("Temperatura: ");
  Serial.print(temperatura);
  Serial.print(" °C | Estado: ");
  Serial.println(obtenerEstado(temperatura));
  
  delay(1000); // Espera 1 segundo entre lecturas
}

void mostrarEnLCD(float temp) {
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temp, 1); // 1 decimal
  lcd.print(" C  ");
}

void controlarTemperatura(float temp) {
  // Apagar todos los LEDs inicialmente
  digitalWrite(ledVerde, LOW);
  digitalWrite(ledAmarillo, LOW);
  digitalWrite(ledRojo, LOW);
  
  // Determinar estado según temperatura
  if (temp < umbralAlerta) {
    // Temperatura normal
    digitalWrite(ledVerde, HIGH);
    lcd.setCursor(0, 1);
    lcd.print("Estado: NORMAL  ");
    noTone(buzzer); // Asegurar que buzzer esté apagado
    buzzerActivo = false;
  } 
  else if (temp >= umbralAlerta && temp < umbralPeligro) {
    // Alerta de temperatura
    digitalWrite(ledAmarillo, HIGH);
    lcd.setCursor(0, 1);
    lcd.print("Estado: ALERTA  ");
    noTone(buzzer); // Asegurar que buzzer esté apagado
    buzzerActivo = false;
  } 
  else {
    // Peligro - temperatura alta
    digitalWrite(ledRojo, HIGH);
    lcd.setCursor(0, 1);
    lcd.print("Estado: PELIGRO ");
    
    // Buzzer intermitente (más profesional)
    controlarBuzzerIntermitente();
  }
}

void controlarBuzzerIntermitente() {
  unsigned long tiempoActual = millis();
  
  if (tiempoActual - tiempoBuzzer >= intervaloBuzzer) {
    if (buzzerActivo) {
      noTone(buzzer);
      buzzerActivo = false;
    } else {
      tone(buzzer, 1000); // Ton de 1000Hz
      buzzerActivo = true;
    }
    tiempoBuzzer = tiempoActual;
  }
}

String obtenerEstado(float temp) {
  if (temp < umbralAlerta) {
    return "NORMAL";
  } else if (temp >= umbralAlerta && temp < umbralPeligro) {
    return "ALERTA";
  } else {
    return "PELIGRO";
  }
}

// Función adicional para testeo (opcional)
void testSistema() {
  // Esta función puede usarse para probar todos los componentes
  Serial.println("=== INICIANDO TEST DEL SISTEMA ===");
  
  // Test LEDs
  digitalWrite(ledVerde, HIGH);
  Serial.println("LED Verde: ENCENDIDO");
  delay(1000);
  digitalWrite(ledVerde, LOW);
  
  digitalWrite(ledAmarillo, HIGH);
  Serial.println("LED Amarillo: ENCENDIDO");
  delay(1000);
  digitalWrite(ledAmarillo, LOW);
  
  digitalWrite(ledRojo, HIGH);
  Serial.println("LED Rojo: ENCENDIDO");
  delay(1000);
  digitalWrite(ledRojo, LOW);
  
  // Test Buzzer
  tone(buzzer, 1000);
  Serial.println("Buzzer: ACTIVADO");
  delay(500);
  noTone(buzzer);
  Serial.println("Buzzer: DESACTIVADO");
  
  // Test LCD
  lcd.clear();
  lcd.print("TEST COMPLETADO");
  lcd.setCursor(0, 1);
  lcd.print("SISTEMA OK");
  
  Serial.println("=== TEST COMPLETADO ===");
  delay(2000);
  lcd.clear();
}

