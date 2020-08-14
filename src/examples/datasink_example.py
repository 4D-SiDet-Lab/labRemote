from labRemote import ec
import datetime, argparse

def main(configFile, sinkName):
    #Create sink
    ds=ec.DataSinkConf()
    ds.setHardwareConfig(configFile)
    sink = ds.getDataSink(sinkName);
    
    sink.startMeasurement("climate", datetime.datetime.now())
    sink.setField("temperature", 48623)
    sink.recordPoint()
    sink.endMeasurement()
    
    sink.setTag("location","fridge")
    sink.startMeasurement("climate", datetime.datetime.now())
    sink.setField("temperature", -23453.1)
    sink.recordPoint()
    sink.endMeasurement()

if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument('configFile', type=str)
    parser.add_argument('sinkName', type=str)
    args = parser.parse_args()
    
    main(args.configFile, args.sinkName)
