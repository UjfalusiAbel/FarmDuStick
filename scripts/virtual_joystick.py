import serial
import uinput
import time

XBOX_VENDOR = 0x045e
XBOX_PRODUCT = 0x028e

events = (
    uinput.ABS_X + (0, 65535, 0, 0),  
    uinput.ABS_Y + (0, 65535, 0, 0), 
    uinput.ABS_RX + (0, 65535, 0, 0), 
    uinput.ABS_RY + (0, 65535, 0, 0),  
    uinput.ABS_Z + (0, 255, 0, 0),     
    uinput.ABS_RZ + (0, 255, 0, 0),    

    uinput.BTN_A,
    uinput.BTN_B,
    uinput.BTN_X,
    uinput.BTN_Y,
    uinput.BTN_TL,
    uinput.BTN_TR,
    uinput.BTN_SELECT,
    uinput.BTN_START,
)

device = uinput.Device(
    events,
    name="Xbox 360 Controller",
    vendor=XBOX_VENDOR,
    product=XBOX_PRODUCT,
    version=0x0110,
    bustype=0x0003
)

print("Xbox 360 Controller emulated!")
time.sleep(1)

ser = serial.Serial('/dev/ttyACM0', 115200, timeout=1)

CENTER = 128

def map_axis(val):
    return int(val * 65535 / 255)

def map_trigger(val, center=128):
    if val < center:
        return int((center - val) * 255 / center), 0
    else:
        return 0, int((val - center) * 255 / (255 - center))

while True:
    line = ser.readline().decode('utf-8').strip()
    if not line:
        continue

    try:
        mainX, mainY, microX, microY, b1, b2, b3 = map(int, line.split(","))

        device.emit(uinput.ABS_X, map_axis(mainX), syn=False)
        device.emit(uinput.ABS_Y, map_axis(mainY), syn=False)

        device.emit(uinput.ABS_RX, map_axis(microX), syn=False)
        device.emit(uinput.ABS_RY, map_axis(microY), syn=False)

        lt, rt = map_trigger(mainY)
        device.emit(uinput.ABS_Z, lt, syn=False)
        device.emit(uinput.ABS_RZ, rt, syn=False)

        device.emit(uinput.BTN_A, b1)        
        device.emit(uinput.BTN_B, b2)        
        device.emit(uinput.BTN_X, b3)     

        device.emit(uinput.BTN_Y, 0)
        device.emit(uinput.BTN_TL, 0)
        device.emit(uinput.BTN_TR, 0)
        device.emit(uinput.BTN_SELECT, 0)
        device.emit(uinput.BTN_START, 0)

        device.syn()

    except ValueError:
        continue