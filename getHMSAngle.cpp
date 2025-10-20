Float_t getHMSAngle(string kin="x60_2"){
  Float_t theta=0; 
  
  if(kin=="x25_1")theta=25.130; //Overall run plan
  if(kin=="x25_2")theta=17.220; //Overall run plan
  if(kin=="x25_3")theta=23.695; 
  if(kin=="x25_4")theta=15.200; //Also 15.201 in NPS run spreadsheet

  if(kin=="x36_1")theta=28.340; //Overall run plan
  if(kin=="x36_2")theta=17.010;
  if(kin=="x36_3")theta=12.375; //12.373 in NPS run spreadsheet
  if(kin=="x36_4")theta=24.770; //Overall run plan
  if(kin=="x36_5")theta=16.435;
  if(kin=="x36_6")theta=26.850; //Also 26.855 in NPS run spreadsheet

  if(kin=="x50_0")theta=25.940; //Also 25.945, 25.939 in NPS run spreadsheet
  if(kin=="x50_1")theta=16.750; //16.746, 16.755, 16.757 in NPS run spreadsheet
  if(kin=="x50_2")theta=12.495; //12.493 in NPS run spreadsheet
  if(kin=="x50_3")theta=16.915; //16.917 in NPS run spreadsheet
  if(kin=="x50_4")theta=16.915; //mislabelling of 50_3 on some runs I guess

  if(kin=="x60_1")theta=39.810; //39.808 in NPS run spreadsheet
  if(kin=="x60_2")theta=22.920; //Nominally 22.930, was 22.934, 22.925 in NPS run spreadsheet, some runs had 22.920 on camera, so used that in mc initially
  if(kin=="x60_3")theta=16.485; //16.483, 16.489, 16.480 in NPS run spreadsheet, later 16.489
  if(kin=="x60_4")theta=19.345; //19.348 in NPS run spreadsheet

  if(kin=="elastic")theta=24.860;

  return theta;
}
