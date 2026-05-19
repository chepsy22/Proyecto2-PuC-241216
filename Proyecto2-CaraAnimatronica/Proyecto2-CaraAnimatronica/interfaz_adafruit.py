import sys
import time
import serial
from Adafruit_IO import MQTTClient

# --- CONFIGURACIÓN DE CREDENCIALES ---
ADAFRUIT_IO_USERNAME = "josecflores"
ADAFRUIT_IO_KEY = "aio_mGcM71ZrOYurIVn0CUOPHbAHrkno"
FEED_SEQUENCES = 'secuencias' 

# --- CONFIGURACIÓN SERIAL ---
try:
    arduino = serial.Serial(port='COM7', baudrate=9600, timeout=0.1)
    print("Conexión serial con Arduino establecida de forma exitosa.")
except Exception as e:
    print(f"Error abriendo el puerto serial: {e}")
    sys.exit(1)

# --- FUNCIONES CALLBACK DE ADAFRUIT IO ---
def connected(client):
    print(f'Conectado a Adafruit IO. Suscribiéndose al feed: {FEED_SEQUENCES}...')
    client.subscribe(FEED_SEQUENCES) 

def disconnected(client):
    print('Se ha desconectado de Adafruit IO.')
    arduino.close()
    sys.exit(1)

def message(client, feed_id, payload):
    print(f'Dato recibido desde Adafruit Dashboard [{feed_id}]: {payload}')
    
    # Si el valor es '0' (botón soltado), lo ignoramos y no enviamos nada al Arduino
    if payload == "0":
        return
        
    # Enviamos el número de la pose correspondiente
    if payload == "1":
        arduino.write(b'1')
        print("Enviando comando de Pose 1 al Arduino...")
    elif payload == "2":
        arduino.write(b'2')
        print("Enviando comando de Pose 2 al Arduino...")
    elif payload == "3":
        arduino.write(b'3')
        print("Enviando comando de Pose 3 al Arduino...")
    elif payload == "4":
        arduino.write(b'4')
        print("Enviando comando de Pose 4 al Arduino...")
# --- INICIALIZACIÓN DEL CLIENTE MQTT ---
client = MQTTClient(ADAFRUIT_IO_USERNAME, ADAFRUIT_IO_KEY)
client.on_connect = connected
client.on_disconnect = disconnected
client.on_message = message

# Conectar e iniciar el bucle en segundo plano
client.connect()
client.loop_background()

print("Esperando interacciones en el Dashboard de Adafruit. Presiona Ctrl+C para salir.")
try:
    while True:
        time.sleep(1)
except KeyboardInterrupt:
    print("\nCerrando aplicación de telemetría.")
    arduino.close()