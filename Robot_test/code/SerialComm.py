import serial
from robot.api.deco import keyword
from robot.api import logger
import time
from serial.tools import list_ports

ser = None

@keyword
def open_serial_port(port, baudrate):
    global ser
    try:
        ser = serial.Serial(port, int(baudrate), timeout=1) 
        logger.info(f"Opened serial port {port} at {baudrate} baud.")
        time.sleep(2)
    except Exception as e:
        raise Exception(f"Failed to open port {port}: {e}")


@keyword
def write_data(data):
    global ser
    if not ser:
        raise Exception("Serial port not open.")
    
    message = (data + '\n').encode('utf-8') 
    ser.write(message)
    logger.info(f"Sent: '{data}'")

@keyword
def wait_for_data(expected_data, timeout_s=5):
    global ser
    if not ser:
        raise Exception("Serial port not open.")

    start_time = time.time()
    timeout = int(timeout_s)
    
    while time.time() - start_time < timeout:
        line_bytes = ser.readline() 
        if line_bytes:
            line = line_bytes.decode('utf-8').strip() 
            
            logger.info(f"Received: '{line}'")
            if line == expected_data:
                logger.info(f"Match found: '{expected_data}'")
                return
        
        time.sleep(0.05)

    raise AssertionError(f"Timeout while waiting for '{expected_data}'.")

@keyword
def close_serial_port():
    global ser
    if ser and ser.is_open:
        ser.close()
        logger.info("Closed serial port.")