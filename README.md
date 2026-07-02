# Robot Pick and Place con Control BLE 🤖🏎️

Sistema robótico móvil seguidor de línea y brazo articulado tipo Pick and Place basado en ESP32, diseñado para la navegación autónoma y la manipulación de objetos mediante servomotores con telemetría inalámbrica en tiempo real.

✅ **Estado del proyecto:** Funcional / Concluido

Este proyecto ha logrado la integración completa de sus sistemas: navegación autónoma por pista mediante sensores infrarrojos, secuencias automatizadas de recolección y descarga, y un panel de control/telemetría web a través de Bluetooth Low Energy (BLE).

## Tecnologías Utilizadas

![ESP32](https://img.shields.io/badge/ESP32-E7352C?style=for-the-badge&logo=espressif&logoColor=white)
![Arduino](https://img.shields.io/badge/Arduino-00979D?style=for-the-badge&logo=Arduino&logoColor=white)
![C++](https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![HTML5](https://img.shields.io/badge/HTML5-E34F26?style=for-the-badge&logo=html5&logoColor=white)
![JavaScript](https://img.shields.io/badge/JavaScript-F7DF1E?style=for-the-badge&logo=javascript&logoColor=black)
![Robótica](https://img.shields.io/badge/Robótica-555555?style=for-the-badge)
![Sistemas_Embebidos](https://img.shields.io/badge/Sistemas_Embebidos-FF9800?style=for-the-badge)

---

## Descripción del Proyecto

El objetivo de este proyecto es desarrollar un sistema robótico Pick and Place capaz de navegar de forma autónoma por una pista y manipular pequeños objetos mediante múltiples servomotores controlados por una placa ESP32.

El robot integra conocimientos de sistemas embebidos, electrónica, diseño mecánico y comunicación inalámbrica de última generación, aplicando conceptos reales de automatización industrial mediante la API Web Bluetooth para prescindir de aplicaciones móviles nativas pesadas.

---

## Características Actuales

* **Navegación Autónoma:** Seguidor de línea mediante un arreglo de 5 sensores infrarrojos con algoritmos de corrección de trayectoria en curvas y giros sobre su propio eje.
* **Estaciones Automatizadas:** Detección de líneas transversales para parada e inicio automático de rutinas del brazo.
* **Brazo Robótico:** Mecanismo de 4 grados de libertad accionado por servomotores para tareas de sujeción y descarga.
* **Control y Telemetría BLE:** WebApp optimizada en tiempo real que recibe el estado de los sensores cada 50ms y permite el envío de comandos manuales (`R` Recoger, `D` Dejar, `P` Parar).
* **Estructura Modular:** Chasis y soportes adaptados para albergar la electrónica y la distribución de potencia.

---

## Componentes de Hardware

* Placa de desarrollo ESP32 (NodeMCU / DevKit V1).
* 4 Servomotores (Base, Brazo, Antebrazo, Pinza).
* 2 Motores DC con reductora + Driver Puente H L298N.
* Arreglo de 5 Sensores Infrarrojos (TCRT5000).
* Módulo de alimentación (Baterías / Fuente regulada externa).
* Chasis estructural y cables de conexión.

---

## Estructura del Repositorio

```text
pick-and-place-robot/
│
├── code/
│   ├── esp32/          <-- Firmware .ino para el ESP32
│   └── mobile-app/     <-- Interfaz Web de control (app-pick-and-place.html)
│
├── docs/
│   ├── paper.pdf       <-- Documentación teórica del proyecto
│   ├── diagrams/       <-- Pinout del ESP32 y diagramas de conexión
│   └── datasheets/     <-- Hojas técnicas de componentes (ESP32, SG90, etc.)
│
├── images/
│   ├── prototype/
│   ├── electronics/
│   └── assembly/
│
├── videos/             <-- Demostraciones de funcionamiento
│
└── README.md
```

---

## Hoja de Ruta del Proyecto
* ✅ Diseño mecánico e impresión/ensamblaje inicial.
* ✅ Programación de la lógica del seguidor de línea en el ESP32.
* ✅ Migración del sistema de control a WebApp BLE (HTML5/JS a través de Chrome).
* ✅ Pruebas funcionales de telemetría de sensores infrarrojos en tiempo real.
* ✅ Sincronización de las rutinas automáticas del brazo robótico.
* ✅ Finalización del repositorio y documentación técnica.

---

## Áreas de Aplicación

* Automatización Industrial y Mecatrónica.
* Robótica Móvil y Manipuladores Cinemáticos.
* Sistemas Embebidos e Internet de las Cosas (IoT).
* Desarrollo de Interfaces de Usuario Web (Web Bluetooth API).
* Electrónica.
* Robótica Educativa.
* Investigación en Automatización.

---

## Autores

* Martin Alloatti
* Alan Benelli

Proyecto universitario desarrollado con el objetivo de aplicar conocimientos de robótica, automatización, sistemas embebidos y electrónica.
