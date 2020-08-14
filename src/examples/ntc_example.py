from labRemote import devcom, com
import time, argparse

# Voltage powering the NTC
voltage=5.0
# Resistance of resistor in voltage divider
Rvdiv=10000.0
# The total voltage across the voltage divider
V=5.0

# Information specific to the NTC
# Part number: 103KT1608
# See https://www.datasheets360.com/pdf/6686957959228959166
# ---------------------------------------------------------
# Reference temperature in Kelvin
refTemp=298.15
# Resistance at reference temperature in ohms
Rref=10000.0
# B value for NTC in Kelvin
Bntc=3435

def main(device, pin):
    c = com.TextSerialCom(device,9600)
    c.setTermination("\r\n")
    c.setTimeout(5)
    c.init()

    sensor=devcom.NTCSensor(pin, c, refTemp, Rref, Bntc, Rvdiv, V)
    sensor.init()

    while True:
        try:
            sensor.read();
        except RuntimeError as e:
            print("Error: "+str(e)+". Continuing")
            time.sleep(1)
            continue
        temp=sensor.temperature()
        print("Temperature: "+str(temp)+" C")
        time.sleep(1)

if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument('deviceport', type=str)
    parser.add_argument('pin', type=int)
    args = parser.parse_args()

    main(args.deviceport, args.pin)
