TGraph2D* getRadCorrW2(string kin = "x60_2", string target = "LH2", Int_t choice = 3)
{
  TGraph2D *graph;
  TString fname;
  ifstream file;
  string word;

  /*if (target == "h")
    fname = "/u/group/nps/mathison/rc-externals/output/rad-corr-data/x60_2_LH2.dat";*/
  
  //if (target == "d")
  //fname = "/u/group/nps/mathison/rc-externals/output/rad-corr-data/x60_2_LD2.dat";

  fname = Form("/u/group/nps/mathison/rc-externals/output/rad-corr-data/%s_%s.dat", kin.c_str(), target.c_str()); //use 5 columns
  Int_t ncols=5;

  
  //fname = "/u/group/nps/mathison/rc-externals/output/rad-corr-data/hms_h_v1_0.dat"; //use 6 columns
  //Int_t ncols=6;

file.open(fname);

  //  cout <<" Is the File open?"<<  file.is_open()<<endl;
    if(file.is_open()==1)
      {
      Int_t nlines=0;
      //if(version=="v996t2")ncols=5;
      while(!file.eof())
	{
	  for (Int_t i=0;i<ncols;i++)
	    {
	      file >> word;
	    }
	  nlines++;
	}
      cout<<"There are " << nlines << " in " << fname<<endl;
      file.close();
      // start at top of file
      file.open(fname);
      //      const int size=nlines-1;
      const int size=nlines;
      Double_t eBeam[size];
      Double_t w2[size];
      Double_t theta[size];
      Double_t born[size];
      Double_t rci[size];
      Double_t y[size];
      Double_t dum;
      for (Int_t i=0;i<size;i++)
	{
	  file >> eBeam[i];
	  file >> w2[i];
	  file >> theta[i];
	  file >> born[i];
	  //	  if(version=="v996t2")file >> dum;
	  if(ncols==5) file >> rci[i];
	  else if(ncols==6) file >> word >> rci[i];
	  else cout << "MODEL TABLE NOT FORMATTED CORRECTLY!!!" << endl;
	  //	  if(i%1000==0.)cout << eBeam[i] <<"\t"<<w2[i]<<"\t"<<theta[i]<<"\t"<<born[i]<<endl;
	  if(choice==1)y[i]=born[i];
	  if(choice==2)y[i]=rci[i];
	  if(choice==3)y[i]=born[i]/rci[i];
	}

      graph=new TGraph2D(size,w2,theta,y);
        }//if file is open
  file.close();
  cout << "a" << endl;
  return graph;

}
