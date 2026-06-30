
// ==================== PickAndPlaceV1 =================================

// ==================== Librerias ======================================

#include <Arduino.h>
#include <ESP32Servo.h>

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

int VEL_AVANZAR     = 100;  // Velocidad constante para ir recto
int VEL_RAPIDA      = 120;  // Velocidad rápida para corregir (Motor exterior)
int VEL_LENTA       = 40;   // Velocidad lenta para corregir (Motor interior)
int VEL_GIRO_FUERTE = 140;  // Velocidad para giros sobre el eje

bool yaDetecto      = false; 


// ==================== Movimiento Principal ==========================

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
    // Motor Izquierdo (ML) más lento, Motor Derecho (MR) más rápido
    // El robot gira a la izquierda.
    
    // Motor Izquierdo (IN)
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    analogWrite (ENA, VEL_LENTA);

    // Motor Derecho (OUT)
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
    analogWrite (ENB, VEL_RAPIDA);
}

void corregirSuaveDerecha() {
    // Motor Izquierdo (ML) más rápido, Motor Derecho (MR) más lento
    // El robot gira a la derecha.
    
    // Motor Izquierdo (OUT)
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    analogWrite (ENA, VEL_RAPIDA);

    // Motor Derecho (IN)
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
    analogWrite (ENB, VEL_LENTA);
}

// === Giro Fuerte (Giro sobre el eje) ===
// Utilizado para buscar la línea si se pierde.

void girarIzqFuerte() {
    
    // Motor Izquierdo hacia atrás, Motor Derecho hacia adelante
    analogWrite (ENA, VEL_GIRO_FUERTE);
    analogWrite (ENB, VEL_GIRO_FUERTE);
    digitalWrite(IN1, LOW);   // Izquierda retrocede
    digitalWrite(IN2, HIGH);
    digitalWrite(IN3, HIGH);  // Derecha avanza
    digitalWrite(IN4, LOW);

}

void girarDerFuerte() {
    
    // Motor Izquierdo hacia adelante, Motor Derecho hacia atrás
    analogWrite (ENA, VEL_GIRO_FUERTE);
    analogWrite (ENB, VEL_GIRO_FUERTE);
    digitalWrite(IN1, HIGH); // Izquierda avanza
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW); // Derecha retrocede
    digitalWrite(IN4, HIGH);

}

// ==================== Secuencia del brazo robotico ====================

void ejecutarBrazo() {
  
  // moverServo(servo, angulo de inicio, angulo final, t de espera entre cada grado);
  // 1)Girar a la izquierda
  moverServo(base, 90, 180, 20);
  delay(3000);

  // 2)Bajar brazo
  moverServo(brazo, 90, 180, 15);
  moverServo(antebrazo, 90, 80, 15);
  delay(3000);

  // 3)Cerrar pinza
  moverServo(pinza, 110, 40, 5);
  delay(3000);

  // 4)Levantar
  moverServo(brazo, 180, 120, 15);
  moverServo(antebrazo, 80, 90, 15);
  delay(3000);

  // 5)Volver al centro
  moverServo(base, 180, 90, 20);
  delay(3000);

  // 6)Extender
  moverServo(brazo, 120, 150, 20);
  moverServo(antebrazo, 90, 70, 20);
  delay(3000);

  // 7)Bajar para soltar
  moverServo(brazo, 150, 180, 15);
  moverServo(antebrazo, 70, 60, 15);
  delay(3000);

  // 8)Abrir pinza
  moverServo(pinza, 40, 110, 5);
  delay(3000);

  // 9)Volver a inicio
  moverServo(brazo, 180, 90, 15);
  moverServo(antebrazo, 60, 90, 15); 
  delay(3000);

}


// ============================================================

void setup() {

  // Pines de sensores
    pinMode(S1, INPUT);
    pinMode(S2, INPUT);
    pinMode(S3, INPUT);
    pinMode(S4, INPUT);
    pinMode(S5, INPUT);

  // Brazo
    base.attach(PIN_BASE);
    brazo.attach(PIN_BRAZO);
    antebrazo.attach(PIN_ANTEBRAZO);
    pinza.attach(PIN_PINZA);

  // Posición inicial
    base.write(90);
    brazo.write(90);
    antebrazo.write(90);
    pinza.write(110);
    delay(1500);

  // Direcciones y PWM (se necesitan para analogWrite)
    pinMode(ENA, OUTPUT);
    pinMode(ENB, OUTPUT);
    pinMode(IN1, OUTPUT);
    pinMode(IN2, OUTPUT);
    pinMode(IN3, OUTPUT);
    pinMode(IN4, OUTPUT);

    parar();
}


// ============================================================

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



void loop() {
    
    int s1 = digitalRead(S1);
    int s2 = digitalRead(S2);
    int s3 = digitalRead(S3);
    int s4 = digitalRead(S4);
    int s5 = digitalRead(S5);

// ==================== DETECCIÓN DE MARCA ====================
    
    if (s1==1 && s2==1 && s3==1 && s4==1 && s5==1 && !yaDetecto) {
        parar();
        
        delay(3000);

        yaDetecto = true;

        ejecutarBrazo();  

        return;
    }

// ==================== RESET DE MARCA (cuando sale) ====================
    if (s1==0 && s2==0 && s3==0 && s4==0 && s5==0) {
        yaDetecto = false;
    }

// ==================== SEGUIDOR DE LÍNEA (TU LÓGICA ACTUAL) ====================

// 1)AVANZAR RECTO

    if (s3 == 1 && s1 == 0 && s2 == 0 && s4 == 0 && s5 == 0) {
        avanzar(VEL_AVANZAR);
    }
    
// 2)CORRECCIÓN SUAVE IZQUIERDA

    else if (s2 == 1) {
        corregirSuaveIzquierda();
    }
    
// 3)CORRECCIÓN SUAVE DERECHA
    
    else if (s4 == 1) {
        corregirSuaveDerecha();
    }
}
