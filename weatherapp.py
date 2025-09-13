import time
import serial
import tkinter as tk

def retrieveInfo(dev, info):
    dev.write(b'A')
    while True:
        line = dev.readline().decode().strip()
        if line:
            tokens = line.split(sep=' ')
            if len(tokens) != 2:
                continue
            info[tokens[0]] = float(tokens[1])
        else:
            break

weatherData = {"P": 0.0, "H": 0.0, "T": 0.0}
elevation = 1525

def getStr(info):
    displayStr = "Pressure: {P:.2f} inHg\nTemperature: {T:.2f} C\nRelative Humidity: {H:.2f}%"
    correctedPressure = info["P"] * pow(1 + (0.0065 * elevation) / 288.15, 5.255)
    return displayStr.format(P=(correctedPressure * 0.000295), T=weatherData["T"], H=weatherData["H"])

# Grab weather data to start off
device = serial.Serial('COM5', 115200, timeout=1)

retrieveInfo(device, weatherData)
print(weatherData)

root = tk.Tk()

root.title("Weather App")

label = tk.Label(root, text="Mini Weather Station")
label.pack(padx=100, pady=10)

info = tk.Label(root, text=getStr(weatherData))
info.pack(pady=40)

def buttonPress():
    retrieveInfo(device, weatherData)
    info.config(text=getStr(weatherData))
    
def elevationButton():
    global elevation
    elevation = int(elevationInput.get())
    info.config(text=getStr(weatherData))


elevationInput = tk.Entry(root, width=30)
elevationInput.pack(pady=10)
resetElevation = tk.Button(root, text="Set Elevation", command=elevationButton)
resetElevation.pack(pady= 5)

button = tk.Button(root, text="Read Device", command=buttonPress)
button.pack(pady=5)

root.mainloop()

device.close()

# device = serial.Serial('COM5', 115200, timeout=1)
# time.sleep(2)

# device.write(b'A')
# while True:
#     line = device.readline().decode().strip()
#     if line:
#         print("Received:", line)
#     else:
#         break

# device.close()
