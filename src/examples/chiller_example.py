from labRemote import chiller, com
import time

device="/dev/ttyUSB1"
baud=9600
target_temp=15

com_obj = com.TextSerialCom(device,baud)
com_obj.setTermination("\r")

chiller_obj = chiller.PolySciLM()
chiller_obj.setCom(com_obj)
chiller_obj.init()
chiller_obj.turnOn()
chiller_obj.setTargetTemperature(target_temp)

while True:
    temp=chiller_obj.measureTemperature()
    print("Temperature: "+str(temp))
    stemp=chiller_obj.getTargetTemperature()
    print("Set Temperature: "+str(stemp))
    time.sleep(1)
