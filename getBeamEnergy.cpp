Float_t getBeamEnergy(string kin="x60_2"){
  Float_t energy=0;
  
  //gets beam energy for mc simulation, where there's not a specific run to pull from the report file

  //nominally:
  //3-pass -> 6.397
  //4-pass -> 8.483
  //5-pass -> 10.558

  //more realistically (i.e. pulled from random report files):
  //3-pass -> about 6.369
  //4-pass -> about 8.454
  //5-pass -> about 10.539

  //using random measured values for now, would be best for each kinematic to pull from its own runs

  if(kin=="x25_1")energy=6.369;
  if(kin=="x25_2")energy=8.454;
  if(kin=="x25_3")energy=8.454;
  if(kin=="x25_4")energy=10.539;

  if(kin=="x36_1")energy=6.369;
  if(kin=="x36_2")energy=8.454;
  if(kin=="x36_3")energy=10.539;
  if(kin=="x36_4")energy=8.454;
  if(kin=="x36_5")energy=10.539;
  if(kin=="x36_6")energy=10.539;

  if(kin=="x50_0")energy=6.369;
  if(kin=="x50_1")energy=8.454;
  if(kin=="x50_2")energy=10.539;
  if(kin=="x50_3")energy=10.539;
  if(kin=="x50_4")energy=10.539; //mislabelling of 50_3 on some runs I guess

  if(kin=="x60_1")energy=6.369;
  if(kin=="x60_2")energy=8.454;
  if(kin=="x60_3")energy=10.539;
  if(kin=="x60_4")energy=10.539;

  if(kin=="elastic")energy=6.639;

  return energy;
}
