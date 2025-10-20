#copied from Dave Gaskell's script. see /group/c-moller/gaskelld/nps/nps_by_day/

import sys,os
import numpy as np
import scipy.optimize as opt
from scipy.optimize import curve_fit
import matplotlib.pyplot as plt
import matplotlib.dates
import datetime as dt
import spin_calc


def nps_pol(mydate,ebeam,mode):

    #mode=0 -> nominal beamE, =1 -> nom beamE + sigma(E), =2 -> nom beamE - sigma(E)
    #sigma(E) = 0.296 MeV (3pass), 0.249 MeV (4pass), 0.456 MeV (5pass)
    #for crude error estimation
    
    newdate = dt.datetime.strptime(mydate,'%Y-%m-%dT%H:%M:%S')
    date=matplotlib.dates.date2num(newdate)
    
    #parameters from my gloable fit
    psource1=8.444602e+01 # ± 7.6e-02
    psource2=8.166899e+01 # ± 1.1e-01
    psource3=8.856884e+01 # ± 2.7e-01
    psource4=8.967013e+01 # ± 4.0e-01
    psource5=8.439785e+01 # ± 1.2e-01
    psource6=8.521213e+01 #± 1.7e-01
    NLE=1.046616e+03 # ± 9.2e-03
    wienoff=4.657013e+00 # ± 7.6e-03
    wienoff2=1.232601e+00 # ± 8.4e-01

    ihall=3 #cuz we only care about hall c
    
    # events that might change polarization at source
    event_date = np.array(["2023-11-01T14:28:00", "2023-11-05T05:23:00", "2023-11-13T08:00:00", "2023-11-15T08:00:00", "2023-11-16T15:32:00", "2023-11-29T14:41:00", "2023-12-01T20:00:00", "2023-12-15T07:20:00",  "2024-01-02T08:00:00", "2024-02-13T10:00:00", "2024-03-11T08:00:00", "2024-03-18T13:00:00", "2024-04-10T12:10:00"])
    neweventdate = [dt.datetime.strptime(d,'%Y-%m-%dT%H:%M:%S') for d in event_date]
    mpevdate = matplotlib.dates.date2num(neweventdate) # convert to matplotlib date
    
    vac_date=mpevdate[1]
    heat_date=mpevdate[3]
    newcathode_date=mpevdate[6]
    heat2_date=mpevdate[8]
    spotm_date=mpevdate[11]

    if date<vac_date:
        psource=psource1
    elif (date>vac_date) and (date<heat_date):
        psource=psource2
    elif (date>heat_date) and (date<newcathode_date):
        psource=psource2
    elif (date>newcathode_date) and (date<newcathode_date+10):
        psource=psource3
    elif (date>newcathode_date+10) and (date<heat2_date):
        psource=psource4
    elif (date>heat2_date) and (date<spotm_date):
        psource=psource5
    elif (date>spotm_date):
        psource=psource6

    #wien angle changes
    wien_date = np.array(["2023-09-01T20:29:53", "2023-11-01T14:28:44", "2023-11-13T08:37:19", "2023-11-16T15:16:04", "2023-11-29T14:40:01", "2023-12-05T10:42:08", "2023-12-05T10:43:03", "2023-12-15T07:02:27", "2023-12-20T07:15:00", "2024-01-03T09:15:50", "2024-01-17T08:42:21", "2024-02-13T10:16:17", "2024-02-13T10:17:41", "2024-03-11T07:13:56", "2024-04-10T08:36:37", "2024-04-23T09:25:09", "2024-05-09T09:15:31", "2024-05-21T00:00:00"])
    newwiendate = [dt.datetime.strptime(d,'%Y-%m-%dT%H:%M:%S') for d in wien_date]
    mpwiendate = matplotlib.dates.date2num(newwiendate) # convert to matplotlib date
    wien_angle = np.array([-48.29999924,-15.30000019,-45.29999924,-30,-50,-49.99769974,-49.99990082,5,0,5,-13.19999981,-47.20000076,-47.59999847,10,0,-39.20000076,0,0])

    if date < mpwiendate[0]:
        print('ERROR: Invalid date')
        return(0)

    i=0
    for x in mpwiendate:
        if date > x:
            i+=1
        else:
            #print(mpwiendate[i-1])
            hwien = wien_angle[i-1]
            #print(hwien)
            break

        
    #pass changes
    #somewhat arbitrary times based on log entries, but should be accurate enough
    '''beam_date = np.array(["2023-09-01T20:29:53","2023-11-13T08:35:00","2024-01-17T08:40:00","2024-03-11T07:15:00","2024-04-23T09:30:00","2024-05-09T09:15:00","2024-05-14T07:00:00","2024-05-15T09:15:00","2024-05-21T00:00:00"])
    newbeamdate = [dt.datetime.strptime(d,'%Y-%m-%dT%H:%M:%S') for d in beam_date]
    mpbeamdate = matplotlib.dates.date2num(newbeamdate) # convert to matplotlib date
    beam_energy = np.array([10538,8456,10538,6369,8456,6370,8456,10538,10538])

    if date < mpbeamdate[0]:
        print('ERROR: Invalid date')
        return(0)

    i=0
    for x in mpbeamdate:
        if date > x:
            i+=1
        else:
            #print(mpbeamdate[i-1])
            ebeam = beam_energy[i-1]
            #print(ebeam)
            break'''
        
    #if 6000 < ebeam and ebeam < 7000:
    if ebeam < 7000:
        npass = 3
        sigmaE = 0.296
    elif 8000 < ebeam and ebeam < 9000:
        npass = 4
        sigmaE = 0.249
    elif 10000 < ebeam and ebeam < 11000:
        npass = 5
        sigmaE = 0.456

    if(mode==1):
        ebeam+=sigmaE
    if(mode==2):
        ebeam-=sigmaE
  
        
    NLETMP=NLE
    SLE=NLETMP
    if npass==5:
        ebeam=ebeam*1.00051
        deltaE=(ebeam-10538.0*1.00051)/5.0
        SLETMP=SLE+deltaE
    if npass==4:
        ebeam=ebeam*(8476.999/8455.22)
        deltaE=(ebeam-8476.999)/4.0 #bogus but seems correct. ask Dave Gaskell
        SLETMP=SLE+deltaE           
    if npass==3:
        ebeam=ebeam*1.0035
        deltaE=(ebeam-6393.9)/3.0
        SLETMP=SLE+deltaE

    INJE=118.15
    print('calling spincalc',psource,npass,hwien,SLETMP)
    if hwien==0.0:
        pcalc, etotcalc = spin_calc.spin_fixed_wien(ihall,npass,hwien+wienoff2,psource,NLETMP,SLETMP,INJE)
    else:
        pcalc, etotcalc = spin_calc.spin_fixed_wien(ihall,npass,hwien+wienoff,psource,NLETMP,SLETMP,INJE)

    return (pcalc,etotcalc)


'''mydate='2024-04-26T12:00:00' #'2023-10-08T14:00:00'  #time and date in this weird format
#mynpass=4 #what pass were we running?
#mybeam=8455 #10537.71 #HALLC:p
#mywien=-30.#-48.3 #Wien angle

(mypol,myebeam_calc)=nps_pol(mydate)

print('Polarization,calculated beam energy:',mypol,myebeam_calc)'''


with open("moller_input.txt","r") as infile:
    dates = infile.read().splitlines()

with open("moller_input_E.txt","r") as Einfile:
    readenergies = Einfile.read().splitlines()

energies = []
for i in readenergies:
    energies.append(float(i))

#print(energies)
#print(dates)

arr_pol = []
arr_polerr_up = []
arr_polerr_down = []
arr_ebeam_calc = []
arr_ebeam_calcerr_up = []
arr_ebeam_calcerr_down = []

j=0
for i in dates:
    (mypol,myebeam_calc) = nps_pol(i,energies[j],0)
    (mypol_up,myebeam_calc_up) = nps_pol(i,energies[j],1)
    (mypol_down,myebeam_calc_down) = nps_pol(i,energies[j],2)
    
    arr_pol.append("{:.2f}".format(mypol))
    arr_polerr_up.append("{:.2f}".format(mypol_up-mypol))
    arr_polerr_down.append("{:.2f}".format(mypol_down-mypol))

    arr_ebeam_calc.append("{:.2f}".format(myebeam_calc))
    arr_ebeam_calcerr_up.append("{:.2f}".format(myebeam_calc_up-myebeam_calc))
    arr_ebeam_calcerr_down.append("{:.2f}".format(myebeam_calc_down-myebeam_calc))
    j+=1

with open("moller_output.txt","w") as outfile:
    for i in range(len(dates)):
        outfile.write(str(i))
        outfile.write("\t")
        outfile.write(dates[i])
        outfile.write("\t")
        outfile.write("{:.2f}".format(energies[i]))
        outfile.write("\t")
        outfile.write(arr_pol[i])
        outfile.write("\t")
        outfile.write(arr_polerr_up[i])
        outfile.write("\t")
        outfile.write(arr_polerr_down[i])
        outfile.write("\n")
