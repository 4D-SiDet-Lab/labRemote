# This program lists all the PS available in labRemote

import glob

PSdir = '../libPS/'
list_of_files = glob.glob(PSdir+'*.h')

print("The available power supplies in labRemote are:")
for i in range(0, len(list_of_files)):
    PS = list_of_files[i].split(PSdir)[1].split('.h')[0]
    print(PS)
    
