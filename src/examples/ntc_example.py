from _labRemote import devcom, com
import time, argparse

# Voltage powering the NTC
voltage=5.0
# Resistance of resistor in voltage divider
Rvdiv=10000.0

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

# TDKNTCG103JF103FTDS Steinhart-Hart coefficients
A = 0.8676453371787721e-3
B = 2.541035850140508e-4
C = 1.868520310774293e-7

def main(port, pin):
    c = com.TextSerialCom(port,9600)
    c.setTermination("\r\n")
    c.setTimeout(5)
    c.init()
    time.sleep(1) # need to nap, otherwise communication error
    
    arduino = devcom.ADCDevComuino(voltage, c)

    sensor = devcom.NTCSensor(pin, arduino, False, refTemp, Rref, Bntc, False, Rvdiv, voltage) # read voltage drop over Rdiv, using beta formula for temperature conversion
    # sensor = devcom.NTCSensor(pin, arduino, True, A, B, C, True, Rvdiv, voltage) # read voltage drop over NTC, using Steinhart-Hart for temperature conversion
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
