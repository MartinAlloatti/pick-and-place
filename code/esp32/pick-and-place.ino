// ==================== PickAndPlaceV1 - VERSION BLE =================================

#include <Arduino.h>
#include <ESP32Servo.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

// ==================== Objetos y Servidor BLE ==============================
BLEServer* pServer = nullptr;
BLECharacteristic* pCharacteristic = nullptr;
bool deviceConnected = false;

// UUIDs Estándar para servicio de puerto serie (UART)
#define SERVICE_UUID           "6E400001-B5A3-F393-E0A9-E50E24DCCA9E"
#define CHARACTERISTIC_UUID_TX "6E400003-B5A3-F393-E0A9-E50E24DCCA9E"
#define CHARACTERISTIC_UUID_RX "6E400002-B5A3-F393-E0A9-E50E24DCCA9E"

// Callbacks para detectar conexión y desconexión del celular
class MyServerCallbacks: public BLEServerCallbacks {
    void onConnect(BLEServer* pServer) {
      deviceConnected = true;
      Serial.println("¡Celular conectado por BLE!");
    }
    void onDisconnect(BLEServer* pServer) {
      deviceConnected = false;
      Serial.println("Celular desconectado. Reiniciando publicidad...");
      pServer->getAdvertising()->start(); 
    }
};

// Callbacks para recibir los comandos del celular ('R', 'D', 'P')
class MyCallbacks: public BLECharacteristicCallbacks {
    void onWrite(BLECharacteristic *pCharacteristic) {
      // Usamos String de Arduino directamente para evitar el error de conversion
      String rxValue = pCharacteristic->getValue();
      
      if (rxValue.length() > 0) {
        char comando = rxValue[0]; 
        Serial.print("Comando recibido por BLE: ");
        Serial.println(comando);
        
        extern void parar();
        extern void brazoRecoger();
        extern void brazoDejar();
        
        if (comando == 'R') {
            parar();
            brazoRecoger();
        }
        else if (comando == 'D') {
            parar();
            brazoDejar();
        }
        else if (comando == 'P') {
            parar();
        }
      }
    }
};

// ==================== Pines Sensores IR ==============================

#define S1 32
#define S2 33
#define S3 34
#define S4 35
#define S5 39

// ==================== Pines servos brazo robotico ====================

Servo base;
Servo brazo;
Servo antebrazo;
Servo pinza;

const int PIN_BASE      = 13;
const int PIN_BRAZO     = 12;
const int PIN_ANTEBRAZO = 14;
const int PIN_PINZA     = 27;

// ==================== Motores L298N ==================================

#define ENA 23
#define IN1 19
#define IN2 18

#define ENB 22
#define IN3 5
#define IN4 17

// ==================== Velocidades (PWM 0-255) =======================

int VEL_AVANZAR     = 110;  // Velocidad constante para ir recto
int VEL_RAPIDA      = 130;  // Velocidad rápida para corregir (Motor exterior)
int VEL_LENTA       = 40;   // Velocidad lenta para corregir (Motor interior)
int VEL_GIRO_FUERTE = 140;  // Velocidad para giros sobre el eje

bool yaDetecto      = false; 
int contadorMarcas  = 0;    // Cuenta cuántas estaciones encontramos en la pista

unsigned long tiempoAnteriorBLE = 0; // Para enviar telemetría sin trabar los motores

// ==================== Función del Servo ====================

void moverServo(Servo &servo, int inicio, int fin, int espera) {
  if (inicio < fin) {
    for (int pos = inicio; pos <= fin; pos++) {
      servo.write(pos);
      delay(espera);
    }
  } else {
    for (int pos = inicio; pos >= fin; pos--) {
      servo.write(pos);
      delay(espera);
    }
  }
}

// ==================== Movimiento Principal Motores ==========================

void avanzar(int vel){
    analogWrite (ENA, vel);
    analogWrite (ENB, vel);
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
}

void parar(){
    analogWrite(ENA, 0);
    analogWrite(ENB, 0);
}

// ==================== FUNCIONES PARA CORRECCIÓN SUAVE (Giro Curvo) ====================

void corregirSuaveIzquierda() {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    analogWrite (ENA, VEL_LENTA);

    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
    analogWrite (ENB, VEL_RAPIDA);
}

void corregirSuaveDerecha() {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    analogWrite (ENA, VEL_RAPIDA);

    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
    analogWrite (ENB, VEL_LENTA);
}

//=================== Giro Fuerte (Giro sobre el eje) ====================

void girarIzqFuerte() {
    analogWrite (ENA, VEL_GIRO_FUERTE);
    analogWrite (ENB, VEL_GIRO_FUERTE);
    digitalWrite(IN1, LOW);   
    digitalWrite(IN2, HIGH);
    digitalWrite(IN3, HIGH);  
    digitalWrite(IN4, LOW);
}

void girarDerFuerte() {
    analogWrite (ENA, VEL_GIRO_FUERTE);
    analogWrite (ENB, VEL_GIRO_FUERTE);
    digitalWrite(IN1, HIGH); 
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);  
    digitalWrite(IN4, HIGH);
}

// ==================== Secuencias del Brazo Robótico ====================

void brazoRecoger() {
  moverServo(base, 90, 0, 8);
  delay(1000);

  moverServo(brazo, 90, 180, 5);
  moverServo(antebrazo, 90, 80, 5);
  delay(1000);

  moverServo(pinza, 110, 40, 5);
  delay(1000);

  moverServo(brazo, 180, 120, 5);
  moverServo(antebrazo, 80, 90, 5);
  delay(1000);

  moverServo(base, 0, 90, 8);
  delay(1000);
}

void brazoDejar() {
  moverServo(base, 90, 0, 8); 
  moverServo(brazo, 120, 150, 5);
  moverServo(antebrazo, 90, 70, 5);
  delay(1000);

  moverServo(brazo, 150, 180, 5);
  moverServo(antebrazo, 70, 60, 5);
  delay(1000);

  moverServo(pinza, 40, 110, 5);
  delay(1000);

  moverServo(brazo, 180, 90, 5);
  moverServo(antebrazo, 60, 90, 5); 
  moverServo(base, 0, 90, 8); 
  delay(1000);
}

// ==================== CONFIGURACIÓN INICIAL (SETUP) ====================

void setup() {
    Serial.begin(115200);
    delay(200);
    Serial.println("--- ENCIENDO ROBOT SEGUIDOR BLE ---");

    pinMode(S1, INPUT);
    pinMode(S2, INPUT);
    pinMode(S3, INPUT);
    pinMode(S4, INPUT);
    pinMode(S5, INPUT);

    base.attach(PIN_BASE);
    brazo.attach(PIN_BRAZO);
    antebrazo.attach(PIN_ANTEBRAZO);
    pinza.attach(PIN_PINZA);

    base.write(90);
    brazo.write(90);
    antebrazo.write(90);
    pinza.write(110);
    delay(1500);

    pinMode(ENA, OUTPUT);
    pinMode(ENB, OUTPUT);
    pinMode(IN1, OUTPUT);
    pinMode(IN2, OUTPUT);
    pinMode(IN3, OUTPUT);
    pinMode(IN4, OUTPUT);

    parar();
    delay(500); 
    
    // ---- Configuración e Inicio del Servidor BLE ----
    BLEDevice::init("PickAndPlace_BLE"); 
    pServer = BLEDevice::createServer();
    pServer->setCallbacks(new MyServerCallbacks());

    BLEService *pService = pServer->createService(SERVICE_UUID);

    pCharacteristic = pService->createCharacteristic(
                        CHARACTERISTIC_UUID_TX,
                        BLECharacteristic::PROPERTY_NOTIFY
                      );
    pCharacteristic->addDescriptor(new BLE2902());

    BLECharacteristic *pRxCharacteristic = pService->createCharacteristic(
                                             CHARACTERISTIC_UUID_RX,
                                             BLECharacteristic::PROPERTY_WRITE
                                           );
    pRxCharacteristic->setCallbacks(new MyCallbacks());

    pService->start();
    pServer->getAdvertising()->start();
    Serial.println("¡Módulo BLE activo y en el aire!");
}

// ==================== BUCLE PRINCIPAL (LOOP) ====================

void loop() {
    int s1 = digitalRead(S1);
    int s2 = digitalRead(S2);
    int s3 = digitalRead(S3);
    int s4 = digitalRead(S4);
    int s5 = digitalRead(S5);

    // 1. ENVIAR TELEMETRÍA SIN BLOQUEAR EL CÓDIGO (Cada 50ms)
    if (deviceConnected && (millis() - tiempoAnteriorBLE >= 50)) {
        tiempoAnteriorBLE = millis();
        String datos = String(s1) + "," + String(s2) + "," + String(s3) + "," + String(s4) + "," + String(s5) + "\n";
        pCharacteristic->setValue(datos.c_str());
        pCharacteristic->notify();
    }

    // 2. DETECCIÓN AUTOMÁTICA DE MARCA TRANSVERSAL (ESTACIÓN)
    if (s1==1 && s2==1 && s3==1 && s4==1 && s5==1 && !yaDetecto) {
        parar();
        delay(1000); 
        
        yaDetecto = true;
        contadorMarcas++; 

        if (contadorMarcas == 1) {
            brazoRecoger();  
        } 
        else if (contadorMarcas == 2) {
            brazoDejar();  
            contadorMarcas = 0; 
        }
        return;
    }

    if (s1==0 && s2==0 && s3==0 && s4==0 && s5==0) {
        yaDetecto = false;
    }

    // 3. LOGICA MEJORADA DE SEGUIDOR DE LÍNEA
    if (s3 == 1 && s2 == 0 && s4 == 0) {
        avanzar(VEL_AVANZAR); // Línea al centro
    }
    else if (s1 == 1) {
        girarIzqFuerte();     // Se está saliendo mucho por la izquierda
    }
    else if (s5 == 1) {
        girarDerFuerte();     // Se está saliendo mucho por la derecha
    }
    else if (s2 == 1) {
        corregirSuaveIzquierda(); // Desvío leve a la izquierda
    }
    else if (s4 == 1) {
        corregirSuaveDerecha();   // Desvío leve a la derecha
    }
}
