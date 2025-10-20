//////////////////////////////////////////////////////////
// This class has been automatically generated on
// Thu Mar 20 17:48:24 2025 by ROOT version 6.30/04
// from TTree T/Hall A Analyzer Output DST
// found on file: /cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_4016_1_-1.root_2nd
//////////////////////////////////////////////////////////

#ifndef online_h
#define online_h

#include <TROOT.h>
#include <TChain.h>
#include <TFile.h>

// Header file for the classes stored in the TTree if any.
#include "THaEvent.h"
#include "THaEvent.h"

class online {
public :
   TTree          *fChain;   //!pointer to the analyzed TTree or TChain
   Int_t           fCurrent; //!current Tree number in a TChain

// Fixed size dimensions of array or collections stored in the TTree if any.

   // Declaration of leaf types
   Double_t        FRXAraw_V;
   Double_t        FRXBraw_V;
   Double_t        FRYAraw_V;
   Double_t        FRYBraw_V;
   Int_t           Ndata_H_dc_1u1_dist;
   Double_t        H_dc_1u1_dist[44];   //[Ndata.H.dc.1u1.dist]
   Int_t           Ndata_H_dc_1u1_pos;
   Double_t        H_dc_1u1_pos[44];   //[Ndata.H.dc.1u1.pos]
   Int_t           Ndata_H_dc_1u1_raw_wirenum;
   Double_t        H_dc_1u1_raw_wirenum[139];   //[Ndata.H.dc.1u1.raw.wirenum]
   Int_t           Ndata_H_dc_1u1_rawnorefcorrtdc;
   Double_t        H_dc_1u1_rawnorefcorrtdc[44];   //[Ndata.H.dc.1u1.rawnorefcorrtdc]
   Int_t           Ndata_H_dc_1u1_rawtdc;
   Double_t        H_dc_1u1_rawtdc[44];   //[Ndata.H.dc.1u1.rawtdc]
   Int_t           Ndata_H_dc_1u1_time;
   Double_t        H_dc_1u1_time[44];   //[Ndata.H.dc.1u1.time]
   Int_t           Ndata_H_dc_1u1_wirenum;
   Double_t        H_dc_1u1_wirenum[44];   //[Ndata.H.dc.1u1.wirenum]
   Int_t           Ndata_H_dc_1u2_dist;
   Double_t        H_dc_1u2_dist[80];   //[Ndata.H.dc.1u2.dist]
   Int_t           Ndata_H_dc_1u2_pos;
   Double_t        H_dc_1u2_pos[80];   //[Ndata.H.dc.1u2.pos]
   Int_t           Ndata_H_dc_1u2_raw_wirenum;
   Double_t        H_dc_1u2_raw_wirenum[237];   //[Ndata.H.dc.1u2.raw.wirenum]
   Int_t           Ndata_H_dc_1u2_rawnorefcorrtdc;
   Double_t        H_dc_1u2_rawnorefcorrtdc[80];   //[Ndata.H.dc.1u2.rawnorefcorrtdc]
   Int_t           Ndata_H_dc_1u2_rawtdc;
   Double_t        H_dc_1u2_rawtdc[80];   //[Ndata.H.dc.1u2.rawtdc]
   Int_t           Ndata_H_dc_1u2_time;
   Double_t        H_dc_1u2_time[80];   //[Ndata.H.dc.1u2.time]
   Int_t           Ndata_H_dc_1u2_wirenum;
   Double_t        H_dc_1u2_wirenum[80];   //[Ndata.H.dc.1u2.wirenum]
   Int_t           Ndata_H_dc_1v1_dist;
   Double_t        H_dc_1v1_dist[44];   //[Ndata.H.dc.1v1.dist]
   Int_t           Ndata_H_dc_1v1_pos;
   Double_t        H_dc_1v1_pos[44];   //[Ndata.H.dc.1v1.pos]
   Int_t           Ndata_H_dc_1v1_raw_wirenum;
   Double_t        H_dc_1v1_raw_wirenum[96];   //[Ndata.H.dc.1v1.raw.wirenum]
   Int_t           Ndata_H_dc_1v1_rawnorefcorrtdc;
   Double_t        H_dc_1v1_rawnorefcorrtdc[44];   //[Ndata.H.dc.1v1.rawnorefcorrtdc]
   Int_t           Ndata_H_dc_1v1_rawtdc;
   Double_t        H_dc_1v1_rawtdc[44];   //[Ndata.H.dc.1v1.rawtdc]
   Int_t           Ndata_H_dc_1v1_time;
   Double_t        H_dc_1v1_time[44];   //[Ndata.H.dc.1v1.time]
   Int_t           Ndata_H_dc_1v1_wirenum;
   Double_t        H_dc_1v1_wirenum[44];   //[Ndata.H.dc.1v1.wirenum]
   Int_t           Ndata_H_dc_1v2_dist;
   Double_t        H_dc_1v2_dist[63];   //[Ndata.H.dc.1v2.dist]
   Int_t           Ndata_H_dc_1v2_pos;
   Double_t        H_dc_1v2_pos[63];   //[Ndata.H.dc.1v2.pos]
   Int_t           Ndata_H_dc_1v2_raw_wirenum;
   Double_t        H_dc_1v2_raw_wirenum[232];   //[Ndata.H.dc.1v2.raw.wirenum]
   Int_t           Ndata_H_dc_1v2_rawnorefcorrtdc;
   Double_t        H_dc_1v2_rawnorefcorrtdc[63];   //[Ndata.H.dc.1v2.rawnorefcorrtdc]
   Int_t           Ndata_H_dc_1v2_rawtdc;
   Double_t        H_dc_1v2_rawtdc[63];   //[Ndata.H.dc.1v2.rawtdc]
   Int_t           Ndata_H_dc_1v2_time;
   Double_t        H_dc_1v2_time[63];   //[Ndata.H.dc.1v2.time]
   Int_t           Ndata_H_dc_1v2_wirenum;
   Double_t        H_dc_1v2_wirenum[63];   //[Ndata.H.dc.1v2.wirenum]
   Int_t           Ndata_H_dc_1x1_dist;
   Double_t        H_dc_1x1_dist[73];   //[Ndata.H.dc.1x1.dist]
   Int_t           Ndata_H_dc_1x1_pos;
   Double_t        H_dc_1x1_pos[73];   //[Ndata.H.dc.1x1.pos]
   Int_t           Ndata_H_dc_1x1_raw_wirenum;
   Double_t        H_dc_1x1_raw_wirenum[284];   //[Ndata.H.dc.1x1.raw.wirenum]
   Int_t           Ndata_H_dc_1x1_rawnorefcorrtdc;
   Double_t        H_dc_1x1_rawnorefcorrtdc[73];   //[Ndata.H.dc.1x1.rawnorefcorrtdc]
   Int_t           Ndata_H_dc_1x1_rawtdc;
   Double_t        H_dc_1x1_rawtdc[73];   //[Ndata.H.dc.1x1.rawtdc]
   Int_t           Ndata_H_dc_1x1_time;
   Double_t        H_dc_1x1_time[73];   //[Ndata.H.dc.1x1.time]
   Int_t           Ndata_H_dc_1x1_wirenum;
   Double_t        H_dc_1x1_wirenum[73];   //[Ndata.H.dc.1x1.wirenum]
   Int_t           Ndata_H_dc_1x2_dist;
   Double_t        H_dc_1x2_dist[88];   //[Ndata.H.dc.1x2.dist]
   Int_t           Ndata_H_dc_1x2_pos;
   Double_t        H_dc_1x2_pos[88];   //[Ndata.H.dc.1x2.pos]
   Int_t           Ndata_H_dc_1x2_raw_wirenum;
   Double_t        H_dc_1x2_raw_wirenum[315];   //[Ndata.H.dc.1x2.raw.wirenum]
   Int_t           Ndata_H_dc_1x2_rawnorefcorrtdc;
   Double_t        H_dc_1x2_rawnorefcorrtdc[88];   //[Ndata.H.dc.1x2.rawnorefcorrtdc]
   Int_t           Ndata_H_dc_1x2_rawtdc;
   Double_t        H_dc_1x2_rawtdc[88];   //[Ndata.H.dc.1x2.rawtdc]
   Int_t           Ndata_H_dc_1x2_time;
   Double_t        H_dc_1x2_time[88];   //[Ndata.H.dc.1x2.time]
   Int_t           Ndata_H_dc_1x2_wirenum;
   Double_t        H_dc_1x2_wirenum[88];   //[Ndata.H.dc.1x2.wirenum]
   Int_t           Ndata_H_dc_2u1_dist;
   Double_t        H_dc_2u1_dist[44];   //[Ndata.H.dc.2u1.dist]
   Int_t           Ndata_H_dc_2u1_pos;
   Double_t        H_dc_2u1_pos[44];   //[Ndata.H.dc.2u1.pos]
   Int_t           Ndata_H_dc_2u1_raw_wirenum;
   Double_t        H_dc_2u1_raw_wirenum[45];   //[Ndata.H.dc.2u1.raw.wirenum]
   Int_t           Ndata_H_dc_2u1_rawnorefcorrtdc;
   Double_t        H_dc_2u1_rawnorefcorrtdc[44];   //[Ndata.H.dc.2u1.rawnorefcorrtdc]
   Int_t           Ndata_H_dc_2u1_rawtdc;
   Double_t        H_dc_2u1_rawtdc[44];   //[Ndata.H.dc.2u1.rawtdc]
   Int_t           Ndata_H_dc_2u1_time;
   Double_t        H_dc_2u1_time[44];   //[Ndata.H.dc.2u1.time]
   Int_t           Ndata_H_dc_2u1_wirenum;
   Double_t        H_dc_2u1_wirenum[44];   //[Ndata.H.dc.2u1.wirenum]
   Int_t           Ndata_H_dc_2u2_dist;
   Double_t        H_dc_2u2_dist[61];   //[Ndata.H.dc.2u2.dist]
   Int_t           Ndata_H_dc_2u2_pos;
   Double_t        H_dc_2u2_pos[61];   //[Ndata.H.dc.2u2.pos]
   Int_t           Ndata_H_dc_2u2_raw_wirenum;
   Double_t        H_dc_2u2_raw_wirenum[66];   //[Ndata.H.dc.2u2.raw.wirenum]
   Int_t           Ndata_H_dc_2u2_rawnorefcorrtdc;
   Double_t        H_dc_2u2_rawnorefcorrtdc[61];   //[Ndata.H.dc.2u2.rawnorefcorrtdc]
   Int_t           Ndata_H_dc_2u2_rawtdc;
   Double_t        H_dc_2u2_rawtdc[61];   //[Ndata.H.dc.2u2.rawtdc]
   Int_t           Ndata_H_dc_2u2_time;
   Double_t        H_dc_2u2_time[61];   //[Ndata.H.dc.2u2.time]
   Int_t           Ndata_H_dc_2u2_wirenum;
   Double_t        H_dc_2u2_wirenum[61];   //[Ndata.H.dc.2u2.wirenum]
   Int_t           Ndata_H_dc_2v1_dist;
   Double_t        H_dc_2v1_dist[49];   //[Ndata.H.dc.2v1.dist]
   Int_t           Ndata_H_dc_2v1_pos;
   Double_t        H_dc_2v1_pos[49];   //[Ndata.H.dc.2v1.pos]
   Int_t           Ndata_H_dc_2v1_raw_wirenum;
   Double_t        H_dc_2v1_raw_wirenum[53];   //[Ndata.H.dc.2v1.raw.wirenum]
   Int_t           Ndata_H_dc_2v1_rawnorefcorrtdc;
   Double_t        H_dc_2v1_rawnorefcorrtdc[49];   //[Ndata.H.dc.2v1.rawnorefcorrtdc]
   Int_t           Ndata_H_dc_2v1_rawtdc;
   Double_t        H_dc_2v1_rawtdc[49];   //[Ndata.H.dc.2v1.rawtdc]
   Int_t           Ndata_H_dc_2v1_time;
   Double_t        H_dc_2v1_time[49];   //[Ndata.H.dc.2v1.time]
   Int_t           Ndata_H_dc_2v1_wirenum;
   Double_t        H_dc_2v1_wirenum[49];   //[Ndata.H.dc.2v1.wirenum]
   Int_t           Ndata_H_dc_2v2_dist;
   Double_t        H_dc_2v2_dist[37];   //[Ndata.H.dc.2v2.dist]
   Int_t           Ndata_H_dc_2v2_pos;
   Double_t        H_dc_2v2_pos[37];   //[Ndata.H.dc.2v2.pos]
   Int_t           Ndata_H_dc_2v2_raw_wirenum;
   Double_t        H_dc_2v2_raw_wirenum[41];   //[Ndata.H.dc.2v2.raw.wirenum]
   Int_t           Ndata_H_dc_2v2_rawnorefcorrtdc;
   Double_t        H_dc_2v2_rawnorefcorrtdc[37];   //[Ndata.H.dc.2v2.rawnorefcorrtdc]
   Int_t           Ndata_H_dc_2v2_rawtdc;
   Double_t        H_dc_2v2_rawtdc[37];   //[Ndata.H.dc.2v2.rawtdc]
   Int_t           Ndata_H_dc_2v2_time;
   Double_t        H_dc_2v2_time[37];   //[Ndata.H.dc.2v2.time]
   Int_t           Ndata_H_dc_2v2_wirenum;
   Double_t        H_dc_2v2_wirenum[37];   //[Ndata.H.dc.2v2.wirenum]
   Int_t           Ndata_H_dc_2x1_dist;
   Double_t        H_dc_2x1_dist[44];   //[Ndata.H.dc.2x1.dist]
   Int_t           Ndata_H_dc_2x1_pos;
   Double_t        H_dc_2x1_pos[44];   //[Ndata.H.dc.2x1.pos]
   Int_t           Ndata_H_dc_2x1_raw_wirenum;
   Double_t        H_dc_2x1_raw_wirenum[52];   //[Ndata.H.dc.2x1.raw.wirenum]
   Int_t           Ndata_H_dc_2x1_rawnorefcorrtdc;
   Double_t        H_dc_2x1_rawnorefcorrtdc[44];   //[Ndata.H.dc.2x1.rawnorefcorrtdc]
   Int_t           Ndata_H_dc_2x1_rawtdc;
   Double_t        H_dc_2x1_rawtdc[44];   //[Ndata.H.dc.2x1.rawtdc]
   Int_t           Ndata_H_dc_2x1_time;
   Double_t        H_dc_2x1_time[44];   //[Ndata.H.dc.2x1.time]
   Int_t           Ndata_H_dc_2x1_wirenum;
   Double_t        H_dc_2x1_wirenum[44];   //[Ndata.H.dc.2x1.wirenum]
   Int_t           Ndata_H_dc_2x2_dist;
   Double_t        H_dc_2x2_dist[51];   //[Ndata.H.dc.2x2.dist]
   Int_t           Ndata_H_dc_2x2_pos;
   Double_t        H_dc_2x2_pos[51];   //[Ndata.H.dc.2x2.pos]
   Int_t           Ndata_H_dc_2x2_raw_wirenum;
   Double_t        H_dc_2x2_raw_wirenum[54];   //[Ndata.H.dc.2x2.raw.wirenum]
   Int_t           Ndata_H_dc_2x2_rawnorefcorrtdc;
   Double_t        H_dc_2x2_rawnorefcorrtdc[51];   //[Ndata.H.dc.2x2.rawnorefcorrtdc]
   Int_t           Ndata_H_dc_2x2_rawtdc;
   Double_t        H_dc_2x2_rawtdc[51];   //[Ndata.H.dc.2x2.rawtdc]
   Int_t           Ndata_H_dc_2x2_time;
   Double_t        H_dc_2x2_time[51];   //[Ndata.H.dc.2x2.time]
   Int_t           Ndata_H_dc_2x2_wirenum;
   Double_t        H_dc_2x2_wirenum[51];   //[Ndata.H.dc.2x2.wirenum]
   Int_t           Ndata_H_dc_Ch1_UX_posx;
   Double_t        H_dc_Ch1_UX_posx[1];   //[Ndata.H.dc.Ch1.UX_posx]
   Int_t           Ndata_H_dc_Ch1_UX_posy;
   Double_t        H_dc_Ch1_UX_posy[1];   //[Ndata.H.dc.Ch1.UX_posy]
   Int_t           Ndata_H_dc_Ch1_U_pos;
   Double_t        H_dc_Ch1_U_pos[1];   //[Ndata.H.dc.Ch1.U_pos]
   Int_t           Ndata_H_dc_Ch1_VX_posx;
   Double_t        H_dc_Ch1_VX_posx[1];   //[Ndata.H.dc.Ch1.VX_posx]
   Int_t           Ndata_H_dc_Ch1_VX_posy;
   Double_t        H_dc_Ch1_VX_posy[1];   //[Ndata.H.dc.Ch1.VX_posy]
   Int_t           Ndata_H_dc_Ch1_V_pos;
   Double_t        H_dc_Ch1_V_pos[1];   //[Ndata.H.dc.Ch1.V_pos]
   Int_t           Ndata_H_dc_Ch1_X_pos;
   Double_t        H_dc_Ch1_X_pos[1];   //[Ndata.H.dc.Ch1.X_pos]
   Int_t           Ndata_H_dc_Ch1_ncombos;
   Double_t        H_dc_Ch1_ncombos[99];   //[Ndata.H.dc.Ch1.ncombos]
   Int_t           Ndata_H_dc_Ch1_sp_nhits;
   Double_t        H_dc_Ch1_sp_nhits[99];   //[Ndata.H.dc.Ch1.sp_nhits]
   Int_t           Ndata_H_dc_Ch1_sphit;
   Double_t        H_dc_Ch1_sphit[19];   //[Ndata.H.dc.Ch1.sphit]
   Int_t           Ndata_H_dc_Ch1_sphit_index;
   Double_t        H_dc_Ch1_sphit_index[102];   //[Ndata.H.dc.Ch1.sphit_index]
   Int_t           Ndata_H_dc_Ch1_stub_x;
   Double_t        H_dc_Ch1_stub_x[99];   //[Ndata.H.dc.Ch1.stub_x]
   Int_t           Ndata_H_dc_Ch1_stub_xp;
   Double_t        H_dc_Ch1_stub_xp[99];   //[Ndata.H.dc.Ch1.stub_xp]
   Int_t           Ndata_H_dc_Ch1_stub_y;
   Double_t        H_dc_Ch1_stub_y[99];   //[Ndata.H.dc.Ch1.stub_y]
   Int_t           Ndata_H_dc_Ch1_stub_yp;
   Double_t        H_dc_Ch1_stub_yp[99];   //[Ndata.H.dc.Ch1.stub_yp]
   Int_t           Ndata_H_dc_Ch2_UX_posx;
   Double_t        H_dc_Ch2_UX_posx[1];   //[Ndata.H.dc.Ch2.UX_posx]
   Int_t           Ndata_H_dc_Ch2_UX_posy;
   Double_t        H_dc_Ch2_UX_posy[1];   //[Ndata.H.dc.Ch2.UX_posy]
   Int_t           Ndata_H_dc_Ch2_U_pos;
   Double_t        H_dc_Ch2_U_pos[1];   //[Ndata.H.dc.Ch2.U_pos]
   Int_t           Ndata_H_dc_Ch2_VX_posx;
   Double_t        H_dc_Ch2_VX_posx[1];   //[Ndata.H.dc.Ch2.VX_posx]
   Int_t           Ndata_H_dc_Ch2_VX_posy;
   Double_t        H_dc_Ch2_VX_posy[1];   //[Ndata.H.dc.Ch2.VX_posy]
   Int_t           Ndata_H_dc_Ch2_V_pos;
   Double_t        H_dc_Ch2_V_pos[1];   //[Ndata.H.dc.Ch2.V_pos]
   Int_t           Ndata_H_dc_Ch2_X_pos;
   Double_t        H_dc_Ch2_X_pos[1];   //[Ndata.H.dc.Ch2.X_pos]
   Int_t           Ndata_H_dc_Ch2_ncombos;
   Double_t        H_dc_Ch2_ncombos[94];   //[Ndata.H.dc.Ch2.ncombos]
   Int_t           Ndata_H_dc_Ch2_sp_nhits;
   Double_t        H_dc_Ch2_sp_nhits[94];   //[Ndata.H.dc.Ch2.sp_nhits]
   Int_t           Ndata_H_dc_Ch2_sphit;
   Double_t        H_dc_Ch2_sphit[18];   //[Ndata.H.dc.Ch2.sphit]
   Int_t           Ndata_H_dc_Ch2_sphit_index;
   Double_t        H_dc_Ch2_sphit_index[103];   //[Ndata.H.dc.Ch2.sphit_index]
   Int_t           Ndata_H_dc_Ch2_stub_x;
   Double_t        H_dc_Ch2_stub_x[94];   //[Ndata.H.dc.Ch2.stub_x]
   Int_t           Ndata_H_dc_Ch2_stub_xp;
   Double_t        H_dc_Ch2_stub_xp[94];   //[Ndata.H.dc.Ch2.stub_xp]
   Int_t           Ndata_H_dc_Ch2_stub_y;
   Double_t        H_dc_Ch2_stub_y[94];   //[Ndata.H.dc.Ch2.stub_y]
   Int_t           Ndata_H_dc_Ch2_stub_yp;
   Double_t        H_dc_Ch2_stub_yp[94];   //[Ndata.H.dc.Ch2.stub_yp]
   Int_t           Ndata_H_dc_dist_best;
   Double_t        H_dc_dist_best[12];   //[Ndata.H.dc.dist_best]
   Int_t           Ndata_H_dc_lr_best;
   Double_t        H_dc_lr_best[12];   //[Ndata.H.dc.lr_best]
   Int_t           Ndata_H_dc_pos_best;
   Double_t        H_dc_pos_best[12];   //[Ndata.H.dc.pos_best]
   Int_t           Ndata_H_dc_residual;
   Double_t        H_dc_residual[12];   //[Ndata.H.dc.residual]
   Int_t           Ndata_H_dc_residualExclPlane;
   Double_t        H_dc_residualExclPlane[12];   //[Ndata.H.dc.residualExclPlane]
   Int_t           Ndata_H_dc_track_chisq;
   Double_t        H_dc_track_chisq[100];   //[Ndata.H.dc.track_chisq]
   Int_t           Ndata_H_dc_track_nhits;
   Double_t        H_dc_track_nhits[100];   //[Ndata.H.dc.track_nhits]
   Int_t           Ndata_H_dc_track_nsp;
   Double_t        H_dc_track_nsp[100];   //[Ndata.H.dc.track_nsp]
   Int_t           Ndata_H_dc_track_sp1ID;
   Double_t        H_dc_track_sp1ID[100];   //[Ndata.H.dc.track_sp1ID]
   Int_t           Ndata_H_dc_track_sp2ID;
   Double_t        H_dc_track_sp2ID[100];   //[Ndata.H.dc.track_sp2ID]
   Int_t           Ndata_H_dc_wireHitDid;
   Double_t        H_dc_wireHitDid[12];   //[Ndata.H.dc.wireHitDid]
   Int_t           Ndata_H_dc_wireHitShould;
   Double_t        H_dc_wireHitShould[12];   //[Ndata.H.dc.wireHitShould]
   Int_t           Ndata_H_dc_x;
   Double_t        H_dc_x[100];   //[Ndata.H.dc.x]
   Int_t           Ndata_H_dc_xp;
   Double_t        H_dc_xp[100];   //[Ndata.H.dc.xp]
   Int_t           Ndata_H_dc_y;
   Double_t        H_dc_y[100];   //[Ndata.H.dc.y]
   Int_t           Ndata_H_dc_yp;
   Double_t        H_dc_yp[100];   //[Ndata.H.dc.yp]
   Int_t           Ndata_NPS_cal_clusE;
   Double_t        NPS_cal_clusE[37];   //[Ndata.NPS.cal.clusE]
   Int_t           Ndata_NPS_cal_clusSize;
   Double_t        NPS_cal_clusSize[37];   //[Ndata.NPS.cal.clusSize]
   Int_t           Ndata_NPS_cal_clusT;
   Double_t        NPS_cal_clusT[37];   //[Ndata.NPS.cal.clusT]
   Int_t           Ndata_NPS_cal_clusX;
   Double_t        NPS_cal_clusX[37];   //[Ndata.NPS.cal.clusX]
   Int_t           Ndata_NPS_cal_clusY;
   Double_t        NPS_cal_clusY[37];   //[Ndata.NPS.cal.clusY]
   Int_t           Ndata_NPS_cal_clusZ;
   Double_t        NPS_cal_clusZ[37];   //[Ndata.NPS.cal.clusZ]
   Int_t           Ndata_NPS_cal_fly_block_clusterID;
   Double_t        NPS_cal_fly_block_clusterID[1080];   //[Ndata.NPS.cal.fly.block_clusterID]
   Int_t           Ndata_NPS_cal_fly_e;
   Double_t        NPS_cal_fly_e[1080];   //[Ndata.NPS.cal.fly.e]
   Int_t           Ndata_NPS_cal_fly_goodAdcTdcDiffTime;
   Double_t        NPS_cal_fly_goodAdcTdcDiffTime[1080];   //[Ndata.NPS.cal.fly.goodAdcTdcDiffTime]
   Int_t           Ndata_NPS_cal_trk_mult;
   Double_t        NPS_cal_trk_mult[37];   //[Ndata.NPS.cal.trk.mult]
   Int_t           Ndata_NPS_cal_trk_p;
   Double_t        NPS_cal_trk_p[37];   //[Ndata.NPS.cal.trk.p]
   Int_t           Ndata_NPS_cal_trk_px;
   Double_t        NPS_cal_trk_px[37];   //[Ndata.NPS.cal.trk.px]
   Int_t           Ndata_NPS_cal_trk_py;
   Double_t        NPS_cal_trk_py[37];   //[Ndata.NPS.cal.trk.py]
   Int_t           Ndata_NPS_cal_trk_pz;
   Double_t        NPS_cal_trk_pz[37];   //[Ndata.NPS.cal.trk.pz]
   Int_t           Ndata_NPS_cal_trk_x;
   Double_t        NPS_cal_trk_x[37];   //[Ndata.NPS.cal.trk.x]
   Int_t           Ndata_NPS_cal_trk_y;
   Double_t        NPS_cal_trk_y[37];   //[Ndata.NPS.cal.trk.y]
   Int_t           Ndata_NPS_cal_vtpClusE;
   Double_t        NPS_cal_vtpClusE[95];   //[Ndata.NPS.cal.vtpClusE]
   Int_t           Ndata_NPS_cal_vtpClusSize;
   Double_t        NPS_cal_vtpClusSize[95];   //[Ndata.NPS.cal.vtpClusSize]
   Int_t           Ndata_NPS_cal_vtpClusTime;
   Double_t        NPS_cal_vtpClusTime[95];   //[Ndata.NPS.cal.vtpClusTime]
   Int_t           Ndata_NPS_cal_vtpClusX;
   Double_t        NPS_cal_vtpClusX[95];   //[Ndata.NPS.cal.vtpClusX]
   Int_t           Ndata_NPS_cal_vtpClusY;
   Double_t        NPS_cal_vtpClusY[95];   //[Ndata.NPS.cal.vtpClusY]
   Int_t           Ndata_T_hms_hEDTM_vecTdcTime;
   Double_t        T_hms_hEDTM_vecTdcTime[1];   //[Ndata.T.hms.hEDTM_vecTdcTime]
   Int_t           Ndata_T_hms_hEDTM_vecTdcTimeRaw;
   Double_t        T_hms_hEDTM_vecTdcTimeRaw[1];   //[Ndata.T.hms.hEDTM_vecTdcTimeRaw]
   Int_t           Ndata_T_hms_hTRIG3_vecTdcTime;
   Double_t        T_hms_hTRIG3_vecTdcTime[2];   //[Ndata.T.hms.hTRIG3_vecTdcTime]
   Int_t           Ndata_T_hms_hTRIG3_vecTdcTimeRaw;
   Double_t        T_hms_hTRIG3_vecTdcTimeRaw[2];   //[Ndata.T.hms.hTRIG3_vecTdcTimeRaw]
   Int_t           Ndata_T_hms_hTRIG6_vecTdcTime;
   Double_t        T_hms_hTRIG6_vecTdcTime[3];   //[Ndata.T.hms.hTRIG6_vecTdcTime]
   Int_t           Ndata_T_hms_hTRIG6_vecTdcTimeRaw;
   Double_t        T_hms_hTRIG6_vecTdcTimeRaw[3];   //[Ndata.T.hms.hTRIG6_vecTdcTimeRaw]
   Double_t        CTime_epCoinTime1_ROC1;
   Double_t        CTime_epCoinTime2_ROC1;
   Double_t        H_cal_eprtracknorm;
   Double_t        H_cal_etotnorm;
   Double_t        H_cal_etottracknorm;
   Double_t        H_cal_etracknorm;
   Double_t        H_cer_npeSum;
   Double_t        H_dc_1u1_RefTime;
   Double_t        H_dc_1u1_nhit;
   Double_t        H_dc_1u2_RefTime;
   Double_t        H_dc_1u2_nhit;
   Double_t        H_dc_1v1_RefTime;
   Double_t        H_dc_1v1_nhit;
   Double_t        H_dc_1v2_RefTime;
   Double_t        H_dc_1v2_nhit;
   Double_t        H_dc_1x1_RefTime;
   Double_t        H_dc_1x1_nhit;
   Double_t        H_dc_1x2_RefTime;
   Double_t        H_dc_1x2_nhit;
   Double_t        H_dc_2u1_RefTime;
   Double_t        H_dc_2u1_nhit;
   Double_t        H_dc_2u2_RefTime;
   Double_t        H_dc_2u2_nhit;
   Double_t        H_dc_2v1_RefTime;
   Double_t        H_dc_2v1_nhit;
   Double_t        H_dc_2v2_RefTime;
   Double_t        H_dc_2v2_nhit;
   Double_t        H_dc_2x1_RefTime;
   Double_t        H_dc_2x1_nhit;
   Double_t        H_dc_2x2_RefTime;
   Double_t        H_dc_2x2_nhit;
   Double_t        H_dc_Ch1_maxhits;
   Double_t        H_dc_Ch1_nhit;
   Double_t        H_dc_Ch1_spacepoints;
   Double_t        H_dc_Ch1_trawhit;
   Double_t        H_dc_Ch2_maxhits;
   Double_t        H_dc_Ch2_nhit;
   Double_t        H_dc_Ch2_spacepoints;
   Double_t        H_dc_Ch2_trawhit;
   Double_t        H_dc_InsideDipoleExit;
   Double_t        H_dc_chisq;
   Double_t        H_dc_gtrack_nsp;
   Double_t        H_dc_nhit;
   Double_t        H_dc_nsp;
   Double_t        H_dc_ntrack;
   Double_t        H_dc_sp1_id;
   Double_t        H_dc_sp2_id;
   Double_t        H_dc_stubtest;
   Double_t        H_dc_tnhit;
   Double_t        H_dc_trawhit;
   Double_t        H_dc_x_fp;
   Double_t        H_dc_xp_fp;
   Double_t        H_dc_y_fp;
   Double_t        H_dc_yp_fp;
   Double_t        H_extcor_delta_dp;
   Double_t        H_extcor_delta_p;
   Double_t        H_extcor_delta_xptar;
   Double_t        H_extcor_dp;
   Double_t        H_extcor_ok;
   Double_t        H_extcor_p;
   Double_t        H_extcor_ph;
   Double_t        H_extcor_px;
   Double_t        H_extcor_py;
   Double_t        H_extcor_pz;
   Double_t        H_extcor_th;
   Double_t        H_extcor_x;
   Double_t        H_extcor_xsieve;
   Double_t        H_extcor_y;
   Double_t        H_extcor_ysieve;
   Double_t        H_gtr_beta;
   Double_t        H_gtr_dp;
   Double_t        H_gtr_index;
   Double_t        H_gtr_ok;
   Double_t        H_gtr_p;
   Double_t        H_gtr_ph;
   Double_t        H_gtr_px;
   Double_t        H_gtr_py;
   Double_t        H_gtr_pz;
   Double_t        H_gtr_th;
   Double_t        H_gtr_x;
   Double_t        H_gtr_y;
   Double_t        H_hod_betanotrack;
   Double_t        H_hod_fpHitsTime;
   Double_t        H_hod_goodscinhit;
   Double_t        H_hod_starttime;
   Double_t        H_kin_Q2;
   Double_t        H_kin_W;
   Double_t        H_kin_W2;
   Double_t        H_kin_epsilon;
   Double_t        H_kin_nu;
   Double_t        H_kin_omega;
   Double_t        H_kin_ph_q;
   Double_t        H_kin_q3m;
   Double_t        H_kin_q_x;
   Double_t        H_kin_q_y;
   Double_t        H_kin_q_z;
   Double_t        H_kin_scat_ang_deg;
   Double_t        H_kin_scat_ang_rad;
   Double_t        H_kin_th_q;
   Double_t        H_kin_x_bj;
   Double_t        H_react_ok;
   Double_t        H_react_x;
   Double_t        H_react_y;
   Double_t        H_react_z;
   Double_t        NPS_cal_etot;
   Double_t        NPS_cal_fly_earray;
   Double_t        NPS_cal_fly_nclust;
   Double_t        NPS_cal_fly_ntracks;
   Double_t        NPS_cal_nclust;
   Double_t        NPS_cal_nhits;
   Double_t        NPS_kin_secondary_Erecoil;
   Double_t        NPS_kin_secondary_MandelS;
   Double_t        NPS_kin_secondary_MandelT;
   Double_t        NPS_kin_secondary_MandelU;
   Double_t        NPS_kin_secondary_Mrecoil;
   Double_t        NPS_kin_secondary_Prec_x;
   Double_t        NPS_kin_secondary_Prec_y;
   Double_t        NPS_kin_secondary_Prec_z;
   Double_t        NPS_kin_secondary_emiss;
   Double_t        NPS_kin_secondary_emiss_nuc;
   Double_t        NPS_kin_secondary_ph_bq;
   Double_t        NPS_kin_secondary_ph_xq;
   Double_t        NPS_kin_secondary_phb_cm;
   Double_t        NPS_kin_secondary_phx_cm;
   Double_t        NPS_kin_secondary_pmiss;
   Double_t        NPS_kin_secondary_pmiss_x;
   Double_t        NPS_kin_secondary_pmiss_y;
   Double_t        NPS_kin_secondary_pmiss_z;
   Double_t        NPS_kin_secondary_px_cm;
   Double_t        NPS_kin_secondary_t_tot_cm;
   Double_t        NPS_kin_secondary_tb;
   Double_t        NPS_kin_secondary_tb_cm;
   Double_t        NPS_kin_secondary_th_bq;
   Double_t        NPS_kin_secondary_th_xq;
   Double_t        NPS_kin_secondary_thb_cm;
   Double_t        NPS_kin_secondary_thx_cm;
   Double_t        NPS_kin_secondary_tx;
   Double_t        NPS_kin_secondary_tx_cm;
   Double_t        NPS_kin_secondary_xangle;
   Double_t        T_helicity_cycle;
   Double_t        T_helicity_hel;
   Double_t        T_helicity_helicity;
   Double_t        T_helicity_helpred;
   Double_t        T_helicity_helrep;
   Double_t        T_helicity_mps;
   Double_t        T_helicity_nqrt;
   Double_t        T_helicity_pcheck;
   Double_t        T_helicity_qrt;
   Double_t        T_hms_hEDTM_tdcMultiplicity;
   Double_t        T_hms_hEDTM_tdcTime;
   Double_t        T_hms_hEDTM_tdcTimeRaw;
   Double_t        T_hms_hTRIG3_tdcMultiplicity;
   Double_t        T_hms_hTRIG3_tdcTime;
   Double_t        T_hms_hTRIG3_tdcTimeRaw;
   Double_t        T_hms_hTRIG6_tdcMultiplicity;
   Double_t        T_hms_hTRIG6_tdcTime;
   Double_t        T_hms_hTRIG6_tdcTimeRaw;
   Double_t        T_hms_npsTRIG1_tdcTimeRaw;
   Double_t        T_hms_npsTRIG6_tdcTimeRaw;
   Double_t        H_rb_raster_frxaRawAdc;
   Double_t        H_rb_raster_frxbRawAdc;
   Double_t        H_rb_raster_fryaRawAdc;
   Double_t        H_rb_raster_frybRawAdc;
   Double_t        IBC3H00CRCUR4;
   Double_t        hac_bcm_average;
   Double_t        ibcm1;
   Double_t        ibcm2;
   Double_t        iunser;
   Double_t        itov3out;
   Double_t        itov4out;
   Double_t        ecHMS_Angle;
   Double_t        ecP_HMS;
   Double_t        ecQ1_Set_Current;
   Double_t        ecQ2_I_True;
   Double_t        ecQ2_Set_Current;
   Double_t        ecQ2_I_True;
   Double_t        ecQ3_Set_Current;
   Double_t        ecQ3_I_True;
   Double_t        ecDI_B_Set_NMR;
   Double_t        ecDI_B_True_NMR;
   Double_t        IPM3H07A_XRAW;
   Double_t        IPM3H07A_YRAW;
   Double_t        IPM3H07B_XRAW;
   Double_t        IPM3H07B_YRAW;
   Double_t        IPM3H07C_XRAW;
   Double_t        IPM3H07C_YRAW;
   Double_t        hcnps_intlk_cz_t_back_1;
   Double_t        hcnps_intlk_cz_t_back_2;
   Double_t        hcnps_intlk_cz_t_back_3;
   Double_t        hcnps_intlk_cz_t_back_4;
   Double_t        hcnps_intlk_cz_t_back_5;
   Double_t        hcnps_intlk_cz_t_back_6;
   Double_t        hcnps_intlk_cz_t_back_7;
   Double_t        hcnps_intlk_cz_t_back_8;
   Double_t        hcnps_intlk_cz_t_back_9;
   Double_t        hcnps_intlk_cz_t_back_10;
   Double_t        hcnps_intlk_cz_t_back_11;
   Double_t        hcnps_intlk_cz_t_back_12;
   Double_t        hcnps_intlk_cz_t_back_13;
   Double_t        hcnps_intlk_cz_t_back_14;
   Double_t        hcnps_intlk_cz_t_back_15;
   Double_t        hcnps_intlk_cz_t_back_16;
   Double_t        hcnps_intlk_cz_t_back_17;
   Double_t        hcnps_intlk_cz_t_back_18;
   Double_t        hcnps_intlk_cz_t_back_19;
   Double_t        hcnps_intlk_cz_t_back_20;
   Double_t        hcnps_intlk_cz_t_back_21;
   Double_t        hcnps_intlk_cz_t_back_22;
   Double_t        hcnps_intlk_cz_t_back_23;
   Double_t        hcnps_intlk_cz_t_back_24;
   Double_t        hcnps_intlk_cz_t_back_25;
   Double_t        hcnps_intlk_cz_t_back_26;
   Double_t        hcnps_intlk_cz_t_back_27;
   Double_t        hcnps_intlk_cz_t_back_28;
   Double_t        hcnps_intlk_cz_t_back_29;
   Double_t        hcnps_intlk_cz_t_back_30;
   Double_t        hcnps_intlk_cz_t_back_31;
   Double_t        hcnps_intlk_cz_t_back_32;
   Double_t        hcnps_intlk_cz_t_back_33;
   Double_t        hcnps_intlk_cz_t_back_34;
   Double_t        hcnps_intlk_cz_t_back_35;
   Double_t        hcnps_intlk_cz_t_back_36;
   Double_t        hcnps_intlk_cz_t_back_37;
   Double_t        hcnps_intlk_cz_t_back_38;
   Double_t        hcnps_intlk_cz_t_back_39;
   Double_t        hcnps_intlk_cz_t_back_40;
   Double_t        hcnps_intlk_cz_t_back_41;
   Double_t        hcnps_intlk_cz_t_back_42;
   Double_t        hcnps_intlk_cz_t_back_43;
   Double_t        hcnps_intlk_cz_t_back_44;
   Double_t        hcnps_intlk_cz_t_back_45;
   Double_t        hcnps_intlk_cz_t_back_46;
   Double_t        hcnps_intlk_cz_t_back_47;
   Double_t        hcnps_intlk_cz_t_back_48;
   Double_t        hcnps_intlk_cz_t_back_49;
   Double_t        hcnps_intlk_cz_t_back_50;
   Double_t        hcnps_intlk_cz_t_back_51;
   Double_t        hcnps_intlk_cz_t_back_52;
   Double_t        hcnps_intlk_cz_t_back_53;
   Double_t        hcnps_intlk_cz_t_back_54;
   Double_t        hcnps_intlk_cz_t_back_55;
   Double_t        hcnps_intlk_cz_t_back_56;
   Double_t        hcnps_intlk_cz_t_front_1;
   Double_t        hcnps_intlk_cz_t_front_2;
   Double_t        hcnps_intlk_cz_t_front_3;
   Double_t        hcnps_intlk_cz_t_front_4;
   Double_t        hcnps_intlk_cz_t_front_5;
   Double_t        hcnps_intlk_cz_t_front_6;
   Double_t        hcnps_intlk_cz_t_front_7;
   Double_t        hcnps_intlk_cz_t_front_8;
   Double_t        hcnps_intlk_cz_t_front_9;
   Double_t        hcnps_intlk_cz_t_front_10;
   Double_t        hcnps_intlk_cz_t_front_11;
   Double_t        hcnps_intlk_cz_t_front_12;
   Double_t        hcnps_intlk_cz_t_front_13;
   Double_t        hcnps_intlk_cz_t_front_14;
   Double_t        hcnps_intlk_cz_t_front_15;
   Double_t        hcnps_intlk_cz_t_front_16;
   Double_t        hcnps_intlk_cz_t_front_17;
   Double_t        hcnps_intlk_cz_t_front_18;
   Double_t        hcnps_intlk_cz_t_front_19;
   Double_t        hcnps_intlk_cz_t_front_20;
   Double_t        hcnps_intlk_cz_t_front_21;
   Double_t        hcnps_intlk_cz_t_front_22;
   Double_t        hcnps_intlk_cz_t_front_23;
   Double_t        hcnps_intlk_cz_t_front_24;
   Double_t        hcnps_intlk_cz_t_front_25;
   Double_t        hcnps_intlk_cz_t_front_26;
   Double_t        hcnps_intlk_cz_t_front_27;
   Double_t        hcnps_intlk_cz_t_front_28;
   Double_t        hcnps_intlk_cz_t_front_29;
   Double_t        hcnps_intlk_cz_t_front_30;
   Double_t        hcnps_intlk_cz_t_front_31;
   Double_t        hcnps_intlk_cz_t_front_32;
   Double_t        hcnps_intlk_cz_t_front_33;
   Double_t        hcnps_intlk_cz_t_front_34;
   Double_t        hcnps_intlk_cz_t_front_35;
   Double_t        hcnps_intlk_cz_t_front_36;
   Double_t        hcnps_intlk_cz_t_front_37;
   Double_t        hcnps_intlk_cz_t_front_38;
   Double_t        hcnps_intlk_cz_t_front_39;
   Double_t        hcnps_intlk_cz_t_front_40;
   Double_t        hcnps_intlk_cz_t_front_41;
   Double_t        hcnps_intlk_cz_t_front_42;
   Double_t        hcnps_intlk_cz_t_front_43;
   Double_t        hcnps_intlk_cz_t_front_44;
   Double_t        hcnps_intlk_cz_t_front_45;
   Double_t        hcnps_intlk_cz_t_front_46;
   Double_t        hcnps_intlk_cz_t_front_47;
   Double_t        hcnps_intlk_cz_t_front_48;
   Double_t        hcnps_intlk_cz_t_front_49;
   Double_t        hcnps_intlk_cz_t_front_50;
   Double_t        hcnps_intlk_cz_t_front_51;
   Double_t        hcnps_intlk_cz_t_front_52;
   Double_t        hcnps_intlk_cz_t_front_53;
   Double_t        hcnps_intlk_cz_t_front_54;
   Double_t        hcnps_intlk_cz_t_front_55;
   Double_t        hcnps_intlk_cz_t_front_56;
   Double_t        hcnps_intlk_chiller_CZ_set_temp;
   Double_t        hcnps_intlk_chiller_EZ_set_temp;
   Double_t        hcnps_intlk_chiller_CZ_read_chiller_temp;
   Double_t        hcnps_intlk_chiller_EZ_read_chiller_temp;
   Double_t        hcnps_intlk_chiller_CZ_read_set_temp;
   Double_t        hcnps_intlk_chiller_EZ_read_set_temp;
 //THaEvent        *Event_Branch;
   ULong64_t       fEvtHdr_fEvtTime;
   UInt_t          fEvtHdr_fEvtNum;
   UInt_t          fEvtHdr_fEvtType;
   UInt_t          fEvtHdr_fEvtLen;
   Int_t           fEvtHdr_fHelicity;
   UInt_t          fEvtHdr_fTrigBits;
   UInt_t          fEvtHdr_fRun;

   // List of branches
   TBranch        *b_FRXAraw_V;   //!
   TBranch        *b_FRXBraw_V;   //!
   TBranch        *b_FRYAraw_V;   //!
   TBranch        *b_FRYBraw_V;   //!
   TBranch        *b_Ndata_H_dc_1u1_dist;   //!
   TBranch        *b_H_dc_1u1_dist;   //!
   TBranch        *b_Ndata_H_dc_1u1_pos;   //!
   TBranch        *b_H_dc_1u1_pos;   //!
   TBranch        *b_Ndata_H_dc_1u1_raw_wirenum;   //!
   TBranch        *b_H_dc_1u1_raw_wirenum;   //!
   TBranch        *b_Ndata_H_dc_1u1_rawnorefcorrtdc;   //!
   TBranch        *b_H_dc_1u1_rawnorefcorrtdc;   //!
   TBranch        *b_Ndata_H_dc_1u1_rawtdc;   //!
   TBranch        *b_H_dc_1u1_rawtdc;   //!
   TBranch        *b_Ndata_H_dc_1u1_time;   //!
   TBranch        *b_H_dc_1u1_time;   //!
   TBranch        *b_Ndata_H_dc_1u1_wirenum;   //!
   TBranch        *b_H_dc_1u1_wirenum;   //!
   TBranch        *b_Ndata_H_dc_1u2_dist;   //!
   TBranch        *b_H_dc_1u2_dist;   //!
   TBranch        *b_Ndata_H_dc_1u2_pos;   //!
   TBranch        *b_H_dc_1u2_pos;   //!
   TBranch        *b_Ndata_H_dc_1u2_raw_wirenum;   //!
   TBranch        *b_H_dc_1u2_raw_wirenum;   //!
   TBranch        *b_Ndata_H_dc_1u2_rawnorefcorrtdc;   //!
   TBranch        *b_H_dc_1u2_rawnorefcorrtdc;   //!
   TBranch        *b_Ndata_H_dc_1u2_rawtdc;   //!
   TBranch        *b_H_dc_1u2_rawtdc;   //!
   TBranch        *b_Ndata_H_dc_1u2_time;   //!
   TBranch        *b_H_dc_1u2_time;   //!
   TBranch        *b_Ndata_H_dc_1u2_wirenum;   //!
   TBranch        *b_H_dc_1u2_wirenum;   //!
   TBranch        *b_Ndata_H_dc_1v1_dist;   //!
   TBranch        *b_H_dc_1v1_dist;   //!
   TBranch        *b_Ndata_H_dc_1v1_pos;   //!
   TBranch        *b_H_dc_1v1_pos;   //!
   TBranch        *b_Ndata_H_dc_1v1_raw_wirenum;   //!
   TBranch        *b_H_dc_1v1_raw_wirenum;   //!
   TBranch        *b_Ndata_H_dc_1v1_rawnorefcorrtdc;   //!
   TBranch        *b_H_dc_1v1_rawnorefcorrtdc;   //!
   TBranch        *b_Ndata_H_dc_1v1_rawtdc;   //!
   TBranch        *b_H_dc_1v1_rawtdc;   //!
   TBranch        *b_Ndata_H_dc_1v1_time;   //!
   TBranch        *b_H_dc_1v1_time;   //!
   TBranch        *b_Ndata_H_dc_1v1_wirenum;   //!
   TBranch        *b_H_dc_1v1_wirenum;   //!
   TBranch        *b_Ndata_H_dc_1v2_dist;   //!
   TBranch        *b_H_dc_1v2_dist;   //!
   TBranch        *b_Ndata_H_dc_1v2_pos;   //!
   TBranch        *b_H_dc_1v2_pos;   //!
   TBranch        *b_Ndata_H_dc_1v2_raw_wirenum;   //!
   TBranch        *b_H_dc_1v2_raw_wirenum;   //!
   TBranch        *b_Ndata_H_dc_1v2_rawnorefcorrtdc;   //!
   TBranch        *b_H_dc_1v2_rawnorefcorrtdc;   //!
   TBranch        *b_Ndata_H_dc_1v2_rawtdc;   //!
   TBranch        *b_H_dc_1v2_rawtdc;   //!
   TBranch        *b_Ndata_H_dc_1v2_time;   //!
   TBranch        *b_H_dc_1v2_time;   //!
   TBranch        *b_Ndata_H_dc_1v2_wirenum;   //!
   TBranch        *b_H_dc_1v2_wirenum;   //!
   TBranch        *b_Ndata_H_dc_1x1_dist;   //!
   TBranch        *b_H_dc_1x1_dist;   //!
   TBranch        *b_Ndata_H_dc_1x1_pos;   //!
   TBranch        *b_H_dc_1x1_pos;   //!
   TBranch        *b_Ndata_H_dc_1x1_raw_wirenum;   //!
   TBranch        *b_H_dc_1x1_raw_wirenum;   //!
   TBranch        *b_Ndata_H_dc_1x1_rawnorefcorrtdc;   //!
   TBranch        *b_H_dc_1x1_rawnorefcorrtdc;   //!
   TBranch        *b_Ndata_H_dc_1x1_rawtdc;   //!
   TBranch        *b_H_dc_1x1_rawtdc;   //!
   TBranch        *b_Ndata_H_dc_1x1_time;   //!
   TBranch        *b_H_dc_1x1_time;   //!
   TBranch        *b_Ndata_H_dc_1x1_wirenum;   //!
   TBranch        *b_H_dc_1x1_wirenum;   //!
   TBranch        *b_Ndata_H_dc_1x2_dist;   //!
   TBranch        *b_H_dc_1x2_dist;   //!
   TBranch        *b_Ndata_H_dc_1x2_pos;   //!
   TBranch        *b_H_dc_1x2_pos;   //!
   TBranch        *b_Ndata_H_dc_1x2_raw_wirenum;   //!
   TBranch        *b_H_dc_1x2_raw_wirenum;   //!
   TBranch        *b_Ndata_H_dc_1x2_rawnorefcorrtdc;   //!
   TBranch        *b_H_dc_1x2_rawnorefcorrtdc;   //!
   TBranch        *b_Ndata_H_dc_1x2_rawtdc;   //!
   TBranch        *b_H_dc_1x2_rawtdc;   //!
   TBranch        *b_Ndata_H_dc_1x2_time;   //!
   TBranch        *b_H_dc_1x2_time;   //!
   TBranch        *b_Ndata_H_dc_1x2_wirenum;   //!
   TBranch        *b_H_dc_1x2_wirenum;   //!
   TBranch        *b_Ndata_H_dc_2u1_dist;   //!
   TBranch        *b_H_dc_2u1_dist;   //!
   TBranch        *b_Ndata_H_dc_2u1_pos;   //!
   TBranch        *b_H_dc_2u1_pos;   //!
   TBranch        *b_Ndata_H_dc_2u1_raw_wirenum;   //!
   TBranch        *b_H_dc_2u1_raw_wirenum;   //!
   TBranch        *b_Ndata_H_dc_2u1_rawnorefcorrtdc;   //!
   TBranch        *b_H_dc_2u1_rawnorefcorrtdc;   //!
   TBranch        *b_Ndata_H_dc_2u1_rawtdc;   //!
   TBranch        *b_H_dc_2u1_rawtdc;   //!
   TBranch        *b_Ndata_H_dc_2u1_time;   //!
   TBranch        *b_H_dc_2u1_time;   //!
   TBranch        *b_Ndata_H_dc_2u1_wirenum;   //!
   TBranch        *b_H_dc_2u1_wirenum;   //!
   TBranch        *b_Ndata_H_dc_2u2_dist;   //!
   TBranch        *b_H_dc_2u2_dist;   //!
   TBranch        *b_Ndata_H_dc_2u2_pos;   //!
   TBranch        *b_H_dc_2u2_pos;   //!
   TBranch        *b_Ndata_H_dc_2u2_raw_wirenum;   //!
   TBranch        *b_H_dc_2u2_raw_wirenum;   //!
   TBranch        *b_Ndata_H_dc_2u2_rawnorefcorrtdc;   //!
   TBranch        *b_H_dc_2u2_rawnorefcorrtdc;   //!
   TBranch        *b_Ndata_H_dc_2u2_rawtdc;   //!
   TBranch        *b_H_dc_2u2_rawtdc;   //!
   TBranch        *b_Ndata_H_dc_2u2_time;   //!
   TBranch        *b_H_dc_2u2_time;   //!
   TBranch        *b_Ndata_H_dc_2u2_wirenum;   //!
   TBranch        *b_H_dc_2u2_wirenum;   //!
   TBranch        *b_Ndata_H_dc_2v1_dist;   //!
   TBranch        *b_H_dc_2v1_dist;   //!
   TBranch        *b_Ndata_H_dc_2v1_pos;   //!
   TBranch        *b_H_dc_2v1_pos;   //!
   TBranch        *b_Ndata_H_dc_2v1_raw_wirenum;   //!
   TBranch        *b_H_dc_2v1_raw_wirenum;   //!
   TBranch        *b_Ndata_H_dc_2v1_rawnorefcorrtdc;   //!
   TBranch        *b_H_dc_2v1_rawnorefcorrtdc;   //!
   TBranch        *b_Ndata_H_dc_2v1_rawtdc;   //!
   TBranch        *b_H_dc_2v1_rawtdc;   //!
   TBranch        *b_Ndata_H_dc_2v1_time;   //!
   TBranch        *b_H_dc_2v1_time;   //!
   TBranch        *b_Ndata_H_dc_2v1_wirenum;   //!
   TBranch        *b_H_dc_2v1_wirenum;   //!
   TBranch        *b_Ndata_H_dc_2v2_dist;   //!
   TBranch        *b_H_dc_2v2_dist;   //!
   TBranch        *b_Ndata_H_dc_2v2_pos;   //!
   TBranch        *b_H_dc_2v2_pos;   //!
   TBranch        *b_Ndata_H_dc_2v2_raw_wirenum;   //!
   TBranch        *b_H_dc_2v2_raw_wirenum;   //!
   TBranch        *b_Ndata_H_dc_2v2_rawnorefcorrtdc;   //!
   TBranch        *b_H_dc_2v2_rawnorefcorrtdc;   //!
   TBranch        *b_Ndata_H_dc_2v2_rawtdc;   //!
   TBranch        *b_H_dc_2v2_rawtdc;   //!
   TBranch        *b_Ndata_H_dc_2v2_time;   //!
   TBranch        *b_H_dc_2v2_time;   //!
   TBranch        *b_Ndata_H_dc_2v2_wirenum;   //!
   TBranch        *b_H_dc_2v2_wirenum;   //!
   TBranch        *b_Ndata_H_dc_2x1_dist;   //!
   TBranch        *b_H_dc_2x1_dist;   //!
   TBranch        *b_Ndata_H_dc_2x1_pos;   //!
   TBranch        *b_H_dc_2x1_pos;   //!
   TBranch        *b_Ndata_H_dc_2x1_raw_wirenum;   //!
   TBranch        *b_H_dc_2x1_raw_wirenum;   //!
   TBranch        *b_Ndata_H_dc_2x1_rawnorefcorrtdc;   //!
   TBranch        *b_H_dc_2x1_rawnorefcorrtdc;   //!
   TBranch        *b_Ndata_H_dc_2x1_rawtdc;   //!
   TBranch        *b_H_dc_2x1_rawtdc;   //!
   TBranch        *b_Ndata_H_dc_2x1_time;   //!
   TBranch        *b_H_dc_2x1_time;   //!
   TBranch        *b_Ndata_H_dc_2x1_wirenum;   //!
   TBranch        *b_H_dc_2x1_wirenum;   //!
   TBranch        *b_Ndata_H_dc_2x2_dist;   //!
   TBranch        *b_H_dc_2x2_dist;   //!
   TBranch        *b_Ndata_H_dc_2x2_pos;   //!
   TBranch        *b_H_dc_2x2_pos;   //!
   TBranch        *b_Ndata_H_dc_2x2_raw_wirenum;   //!
   TBranch        *b_H_dc_2x2_raw_wirenum;   //!
   TBranch        *b_Ndata_H_dc_2x2_rawnorefcorrtdc;   //!
   TBranch        *b_H_dc_2x2_rawnorefcorrtdc;   //!
   TBranch        *b_Ndata_H_dc_2x2_rawtdc;   //!
   TBranch        *b_H_dc_2x2_rawtdc;   //!
   TBranch        *b_Ndata_H_dc_2x2_time;   //!
   TBranch        *b_H_dc_2x2_time;   //!
   TBranch        *b_Ndata_H_dc_2x2_wirenum;   //!
   TBranch        *b_H_dc_2x2_wirenum;   //!
   TBranch        *b_Ndata_H_dc_Ch1_UX_posx;   //!
   TBranch        *b_H_dc_Ch1_UX_posx;   //!
   TBranch        *b_Ndata_H_dc_Ch1_UX_posy;   //!
   TBranch        *b_H_dc_Ch1_UX_posy;   //!
   TBranch        *b_Ndata_H_dc_Ch1_U_pos;   //!
   TBranch        *b_H_dc_Ch1_U_pos;   //!
   TBranch        *b_Ndata_H_dc_Ch1_VX_posx;   //!
   TBranch        *b_H_dc_Ch1_VX_posx;   //!
   TBranch        *b_Ndata_H_dc_Ch1_VX_posy;   //!
   TBranch        *b_H_dc_Ch1_VX_posy;   //!
   TBranch        *b_Ndata_H_dc_Ch1_V_pos;   //!
   TBranch        *b_H_dc_Ch1_V_pos;   //!
   TBranch        *b_Ndata_H_dc_Ch1_X_pos;   //!
   TBranch        *b_H_dc_Ch1_X_pos;   //!
   TBranch        *b_Ndata_H_dc_Ch1_ncombos;   //!
   TBranch        *b_H_dc_Ch1_ncombos;   //!
   TBranch        *b_Ndata_H_dc_Ch1_sp_nhits;   //!
   TBranch        *b_H_dc_Ch1_sp_nhits;   //!
   TBranch        *b_Ndata_H_dc_Ch1_sphit;   //!
   TBranch        *b_H_dc_Ch1_sphit;   //!
   TBranch        *b_Ndata_H_dc_Ch1_sphit_index;   //!
   TBranch        *b_H_dc_Ch1_sphit_index;   //!
   TBranch        *b_Ndata_H_dc_Ch1_stub_x;   //!
   TBranch        *b_H_dc_Ch1_stub_x;   //!
   TBranch        *b_Ndata_H_dc_Ch1_stub_xp;   //!
   TBranch        *b_H_dc_Ch1_stub_xp;   //!
   TBranch        *b_Ndata_H_dc_Ch1_stub_y;   //!
   TBranch        *b_H_dc_Ch1_stub_y;   //!
   TBranch        *b_Ndata_H_dc_Ch1_stub_yp;   //!
   TBranch        *b_H_dc_Ch1_stub_yp;   //!
   TBranch        *b_Ndata_H_dc_Ch2_UX_posx;   //!
   TBranch        *b_H_dc_Ch2_UX_posx;   //!
   TBranch        *b_Ndata_H_dc_Ch2_UX_posy;   //!
   TBranch        *b_H_dc_Ch2_UX_posy;   //!
   TBranch        *b_Ndata_H_dc_Ch2_U_pos;   //!
   TBranch        *b_H_dc_Ch2_U_pos;   //!
   TBranch        *b_Ndata_H_dc_Ch2_VX_posx;   //!
   TBranch        *b_H_dc_Ch2_VX_posx;   //!
   TBranch        *b_Ndata_H_dc_Ch2_VX_posy;   //!
   TBranch        *b_H_dc_Ch2_VX_posy;   //!
   TBranch        *b_Ndata_H_dc_Ch2_V_pos;   //!
   TBranch        *b_H_dc_Ch2_V_pos;   //!
   TBranch        *b_Ndata_H_dc_Ch2_X_pos;   //!
   TBranch        *b_H_dc_Ch2_X_pos;   //!
   TBranch        *b_Ndata_H_dc_Ch2_ncombos;   //!
   TBranch        *b_H_dc_Ch2_ncombos;   //!
   TBranch        *b_Ndata_H_dc_Ch2_sp_nhits;   //!
   TBranch        *b_H_dc_Ch2_sp_nhits;   //!
   TBranch        *b_Ndata_H_dc_Ch2_sphit;   //!
   TBranch        *b_H_dc_Ch2_sphit;   //!
   TBranch        *b_Ndata_H_dc_Ch2_sphit_index;   //!
   TBranch        *b_H_dc_Ch2_sphit_index;   //!
   TBranch        *b_Ndata_H_dc_Ch2_stub_x;   //!
   TBranch        *b_H_dc_Ch2_stub_x;   //!
   TBranch        *b_Ndata_H_dc_Ch2_stub_xp;   //!
   TBranch        *b_H_dc_Ch2_stub_xp;   //!
   TBranch        *b_Ndata_H_dc_Ch2_stub_y;   //!
   TBranch        *b_H_dc_Ch2_stub_y;   //!
   TBranch        *b_Ndata_H_dc_Ch2_stub_yp;   //!
   TBranch        *b_H_dc_Ch2_stub_yp;   //!
   TBranch        *b_Ndata_H_dc_dist_best;   //!
   TBranch        *b_H_dc_dist_best;   //!
   TBranch        *b_Ndata_H_dc_lr_best;   //!
   TBranch        *b_H_dc_lr_best;   //!
   TBranch        *b_Ndata_H_dc_pos_best;   //!
   TBranch        *b_H_dc_pos_best;   //!
   TBranch        *b_Ndata_H_dc_residual;   //!
   TBranch        *b_H_dc_residual;   //!
   TBranch        *b_Ndata_H_dc_residualExclPlane;   //!
   TBranch        *b_H_dc_residualExclPlane;   //!
   TBranch        *b_Ndata_H_dc_track_chisq;   //!
   TBranch        *b_H_dc_track_chisq;   //!
   TBranch        *b_Ndata_H_dc_track_nhits;   //!
   TBranch        *b_H_dc_track_nhits;   //!
   TBranch        *b_Ndata_H_dc_track_nsp;   //!
   TBranch        *b_H_dc_track_nsp;   //!
   TBranch        *b_Ndata_H_dc_track_sp1ID;   //!
   TBranch        *b_H_dc_track_sp1ID;   //!
   TBranch        *b_Ndata_H_dc_track_sp2ID;   //!
   TBranch        *b_H_dc_track_sp2ID;   //!
   TBranch        *b_Ndata_H_dc_wireHitDid;   //!
   TBranch        *b_H_dc_wireHitDid;   //!
   TBranch        *b_Ndata_H_dc_wireHitShould;   //!
   TBranch        *b_H_dc_wireHitShould;   //!
   TBranch        *b_Ndata_H_dc_x;   //!
   TBranch        *b_H_dc_x;   //!
   TBranch        *b_Ndata_H_dc_xp;   //!
   TBranch        *b_H_dc_xp;   //!
   TBranch        *b_Ndata_H_dc_y;   //!
   TBranch        *b_H_dc_y;   //!
   TBranch        *b_Ndata_H_dc_yp;   //!
   TBranch        *b_H_dc_yp;   //!
   TBranch        *b_Ndata_NPS_cal_clusE;   //!
   TBranch        *b_NPS_cal_clusE;   //!
   TBranch        *b_Ndata_NPS_cal_clusSize;   //!
   TBranch        *b_NPS_cal_clusSize;   //!
   TBranch        *b_Ndata_NPS_cal_clusT;   //!
   TBranch        *b_NPS_cal_clusT;   //!
   TBranch        *b_Ndata_NPS_cal_clusX;   //!
   TBranch        *b_NPS_cal_clusX;   //!
   TBranch        *b_Ndata_NPS_cal_clusY;   //!
   TBranch        *b_NPS_cal_clusY;   //!
   TBranch        *b_Ndata_NPS_cal_clusZ;   //!
   TBranch        *b_NPS_cal_clusZ;   //!
   TBranch        *b_Ndata_NPS_cal_fly_block_clusterID;   //!
   TBranch        *b_NPS_cal_fly_block_clusterID;   //!
   TBranch        *b_Ndata_NPS_cal_fly_e;   //!
   TBranch        *b_NPS_cal_fly_e;   //!
   TBranch        *b_Ndata_NPS_cal_fly_goodAdcTdcDiffTime;   //!
   TBranch        *b_NPS_cal_fly_goodAdcTdcDiffTime;   //!
   TBranch        *b_Ndata_NPS_cal_trk_mult;   //!
   TBranch        *b_NPS_cal_trk_mult;   //!
   TBranch        *b_Ndata_NPS_cal_trk_p;   //!
   TBranch        *b_NPS_cal_trk_p;   //!
   TBranch        *b_Ndata_NPS_cal_trk_px;   //!
   TBranch        *b_NPS_cal_trk_px;   //!
   TBranch        *b_Ndata_NPS_cal_trk_py;   //!
   TBranch        *b_NPS_cal_trk_py;   //!
   TBranch        *b_Ndata_NPS_cal_trk_pz;   //!
   TBranch        *b_NPS_cal_trk_pz;   //!
   TBranch        *b_Ndata_NPS_cal_trk_x;   //!
   TBranch        *b_NPS_cal_trk_x;   //!
   TBranch        *b_Ndata_NPS_cal_trk_y;   //!
   TBranch        *b_NPS_cal_trk_y;   //!
   TBranch        *b_Ndata_NPS_cal_vtpClusE;   //!
   TBranch        *b_NPS_cal_vtpClusE;   //!
   TBranch        *b_Ndata_NPS_cal_vtpClusSize;   //!
   TBranch        *b_NPS_cal_vtpClusSize;   //!
   TBranch        *b_Ndata_NPS_cal_vtpClusTime;   //!
   TBranch        *b_NPS_cal_vtpClusTime;   //!
   TBranch        *b_Ndata_NPS_cal_vtpClusX;   //!
   TBranch        *b_NPS_cal_vtpClusX;   //!
   TBranch        *b_Ndata_NPS_cal_vtpClusY;   //!
   TBranch        *b_NPS_cal_vtpClusY;   //!
   TBranch        *b_Ndata_T_hms_hEDTM_vecTdcTime;   //!
   TBranch        *b_T_hms_hEDTM_vecTdcTime;   //!
   TBranch        *b_Ndata_T_hms_hEDTM_vecTdcTimeRaw;   //!
   TBranch        *b_T_hms_hEDTM_vecTdcTimeRaw;   //!
   TBranch        *b_Ndata_T_hms_hTRIG3_vecTdcTime;   //!
   TBranch        *b_T_hms_hTRIG3_vecTdcTime;   //!
   TBranch        *b_Ndata_T_hms_hTRIG3_vecTdcTimeRaw;   //!
   TBranch        *b_T_hms_hTRIG3_vecTdcTimeRaw;   //!
   TBranch        *b_Ndata_T_hms_hTRIG6_vecTdcTime;   //!
   TBranch        *b_T_hms_hTRIG6_vecTdcTime;   //!
   TBranch        *b_Ndata_T_hms_hTRIG6_vecTdcTimeRaw;   //!
   TBranch        *b_T_hms_hTRIG6_vecTdcTimeRaw;   //!
   TBranch        *b_CTime_epCoinTime1_ROC1;   //!
   TBranch        *b_CTime_epCoinTime2_ROC1;   //!
   TBranch        *b_H_cal_eprtracknorm;   //!
   TBranch        *b_H_cal_etotnorm;   //!
   TBranch        *b_H_cal_etottracknorm;   //!
   TBranch        *b_H_cal_etracknorm;   //!
   TBranch        *b_H_cer_npeSum;   //!
   TBranch        *b_H_dc_1u1_RefTime;   //!
   TBranch        *b_H_dc_1u1_nhit;   //!
   TBranch        *b_H_dc_1u2_RefTime;   //!
   TBranch        *b_H_dc_1u2_nhit;   //!
   TBranch        *b_H_dc_1v1_RefTime;   //!
   TBranch        *b_H_dc_1v1_nhit;   //!
   TBranch        *b_H_dc_1v2_RefTime;   //!
   TBranch        *b_H_dc_1v2_nhit;   //!
   TBranch        *b_H_dc_1x1_RefTime;   //!
   TBranch        *b_H_dc_1x1_nhit;   //!
   TBranch        *b_H_dc_1x2_RefTime;   //!
   TBranch        *b_H_dc_1x2_nhit;   //!
   TBranch        *b_H_dc_2u1_RefTime;   //!
   TBranch        *b_H_dc_2u1_nhit;   //!
   TBranch        *b_H_dc_2u2_RefTime;   //!
   TBranch        *b_H_dc_2u2_nhit;   //!
   TBranch        *b_H_dc_2v1_RefTime;   //!
   TBranch        *b_H_dc_2v1_nhit;   //!
   TBranch        *b_H_dc_2v2_RefTime;   //!
   TBranch        *b_H_dc_2v2_nhit;   //!
   TBranch        *b_H_dc_2x1_RefTime;   //!
   TBranch        *b_H_dc_2x1_nhit;   //!
   TBranch        *b_H_dc_2x2_RefTime;   //!
   TBranch        *b_H_dc_2x2_nhit;   //!
   TBranch        *b_H_dc_Ch1_maxhits;   //!
   TBranch        *b_H_dc_Ch1_nhit;   //!
   TBranch        *b_H_dc_Ch1_spacepoints;   //!
   TBranch        *b_H_dc_Ch1_trawhit;   //!
   TBranch        *b_H_dc_Ch2_maxhits;   //!
   TBranch        *b_H_dc_Ch2_nhit;   //!
   TBranch        *b_H_dc_Ch2_spacepoints;   //!
   TBranch        *b_H_dc_Ch2_trawhit;   //!
   TBranch        *b_H_dc_InsideDipoleExit;   //!
   TBranch        *b_H_dc_chisq;   //!
   TBranch        *b_H_dc_gtrack_nsp;   //!
   TBranch        *b_H_dc_nhit;   //!
   TBranch        *b_H_dc_nsp;   //!
   TBranch        *b_H_dc_ntrack;   //!
   TBranch        *b_H_dc_sp1_id;   //!
   TBranch        *b_H_dc_sp2_id;   //!
   TBranch        *b_H_dc_stubtest;   //!
   TBranch        *b_H_dc_tnhit;   //!
   TBranch        *b_H_dc_trawhit;   //!
   TBranch        *b_H_dc_x_fp;   //!
   TBranch        *b_H_dc_xp_fp;   //!
   TBranch        *b_H_dc_y_fp;   //!
   TBranch        *b_H_dc_yp_fp;   //!
   TBranch        *b_H_extcor_delta_dp;   //!
   TBranch        *b_H_extcor_delta_p;   //!
   TBranch        *b_H_extcor_delta_xptar;   //!
   TBranch        *b_H_extcor_dp;   //!
   TBranch        *b_H_extcor_ok;   //!
   TBranch        *b_H_extcor_p;   //!
   TBranch        *b_H_extcor_ph;   //!
   TBranch        *b_H_extcor_px;   //!
   TBranch        *b_H_extcor_py;   //!
   TBranch        *b_H_extcor_pz;   //!
   TBranch        *b_H_extcor_th;   //!
   TBranch        *b_H_extcor_x;   //!
   TBranch        *b_H_extcor_xsieve;   //!
   TBranch        *b_H_extcor_y;   //!
   TBranch        *b_H_extcor_ysieve;   //!
   TBranch        *b_H_gtr_beta;   //!
   TBranch        *b_H_gtr_dp;   //!
   TBranch        *b_H_gtr_index;   //!
   TBranch        *b_H_gtr_ok;   //!
   TBranch        *b_H_gtr_p;   //!
   TBranch        *b_H_gtr_ph;   //!
   TBranch        *b_H_gtr_px;   //!
   TBranch        *b_H_gtr_py;   //!
   TBranch        *b_H_gtr_pz;   //!
   TBranch        *b_H_gtr_th;   //!
   TBranch        *b_H_gtr_x;   //!
   TBranch        *b_H_gtr_y;   //!
   TBranch        *b_H_hod_betanotrack;   //!
   TBranch        *b_H_hod_fpHitsTime;   //!
   TBranch        *b_H_hod_goodscinhit;   //!
   TBranch        *b_H_hod_starttime;   //!
   TBranch        *b_H_kin_Q2;   //!
   TBranch        *b_H_kin_W;   //!
   TBranch        *b_H_kin_W2;   //!
   TBranch        *b_H_kin_epsilon;   //!
   TBranch        *b_H_kin_nu;   //!
   TBranch        *b_H_kin_omega;   //!
   TBranch        *b_H_kin_ph_q;   //!
   TBranch        *b_H_kin_q3m;   //!
   TBranch        *b_H_kin_q_x;   //!
   TBranch        *b_H_kin_q_y;   //!
   TBranch        *b_H_kin_q_z;   //!
   TBranch        *b_H_kin_scat_ang_deg;   //!
   TBranch        *b_H_kin_scat_ang_rad;   //!
   TBranch        *b_H_kin_th_q;   //!
   TBranch        *b_H_kin_x_bj;   //!
   TBranch        *b_H_react_ok;   //!
   TBranch        *b_H_react_x;   //!
   TBranch        *b_H_react_y;   //!
   TBranch        *b_H_react_z;   //!
   TBranch        *b_NPS_cal_etot;   //!
   TBranch        *b_NPS_cal_fly_earray;   //!
   TBranch        *b_NPS_cal_fly_nclust;   //!
   TBranch        *b_NPS_cal_fly_ntracks;   //!
   TBranch        *b_NPS_cal_nclust;   //!
   TBranch        *b_NPS_cal_nhits;   //!
   TBranch        *b_NPS_kin_secondary_Erecoil;   //!
   TBranch        *b_NPS_kin_secondary_MandelS;   //!
   TBranch        *b_NPS_kin_secondary_MandelT;   //!
   TBranch        *b_NPS_kin_secondary_MandelU;   //!
   TBranch        *b_NPS_kin_secondary_Mrecoil;   //!
   TBranch        *b_NPS_kin_secondary_Prec_x;   //!
   TBranch        *b_NPS_kin_secondary_Prec_y;   //!
   TBranch        *b_NPS_kin_secondary_Prec_z;   //!
   TBranch        *b_NPS_kin_secondary_emiss;   //!
   TBranch        *b_NPS_kin_secondary_emiss_nuc;   //!
   TBranch        *b_NPS_kin_secondary_ph_bq;   //!
   TBranch        *b_NPS_kin_secondary_ph_xq;   //!
   TBranch        *b_NPS_kin_secondary_phb_cm;   //!
   TBranch        *b_NPS_kin_secondary_phx_cm;   //!
   TBranch        *b_NPS_kin_secondary_pmiss;   //!
   TBranch        *b_NPS_kin_secondary_pmiss_x;   //!
   TBranch        *b_NPS_kin_secondary_pmiss_y;   //!
   TBranch        *b_NPS_kin_secondary_pmiss_z;   //!
   TBranch        *b_NPS_kin_secondary_px_cm;   //!
   TBranch        *b_NPS_kin_secondary_t_tot_cm;   //!
   TBranch        *b_NPS_kin_secondary_tb;   //!
   TBranch        *b_NPS_kin_secondary_tb_cm;   //!
   TBranch        *b_NPS_kin_secondary_th_bq;   //!
   TBranch        *b_NPS_kin_secondary_th_xq;   //!
   TBranch        *b_NPS_kin_secondary_thb_cm;   //!
   TBranch        *b_NPS_kin_secondary_thx_cm;   //!
   TBranch        *b_NPS_kin_secondary_tx;   //!
   TBranch        *b_NPS_kin_secondary_tx_cm;   //!
   TBranch        *b_NPS_kin_secondary_xangle;   //!
   TBranch        *b_T_helicity_cycle;   //!
   TBranch        *b_T_helicity_hel;   //!
   TBranch        *b_T_helicity_helicity;   //!
   TBranch        *b_T_helicity_helpred;   //!
   TBranch        *b_T_helicity_helrep;   //!
   TBranch        *b_T_helicity_mps;   //!
   TBranch        *b_T_helicity_nqrt;   //!
   TBranch        *b_T_helicity_pcheck;   //!
   TBranch        *b_T_helicity_qrt;   //!
   TBranch        *b_T_hms_hEDTM_tdcMultiplicity;   //!
   TBranch        *b_T_hms_hEDTM_tdcTime;   //!
   TBranch        *b_T_hms_hEDTM_tdcTimeRaw;   //!
   TBranch        *b_T_hms_hTRIG3_tdcMultiplicity;   //!
   TBranch        *b_T_hms_hTRIG3_tdcTime;   //!
   TBranch        *b_T_hms_hTRIG3_tdcTimeRaw;   //!
   TBranch        *b_T_hms_hTRIG6_tdcMultiplicity;   //!
   TBranch        *b_T_hms_hTRIG6_tdcTime;   //!
   TBranch        *b_T_hms_hTRIG6_tdcTimeRaw;   //!
   TBranch        *b_T_hms_npsTRIG1_tdcTimeRaw;   //!
   TBranch        *b_T_hms_npsTRIG6_tdcTimeRaw;   //!
   TBranch        *b_H_rb_raster_frxaRawAdc;   //!
   TBranch        *b_H_rb_raster_frxbRawAdc;   //!
   TBranch        *b_H_rb_raster_fryaRawAdc;   //!
   TBranch        *b_H_rb_raster_frybRawAdc;   //!
   TBranch        *b_IBC3H00CRCUR4;   //!
   TBranch        *b_hac_bcm_average;   //!
   TBranch        *b_ibcm1;   //!
   TBranch        *b_ibcm2;   //!
   TBranch        *b_iunser;   //!
   TBranch        *b_itov3out;   //!
   TBranch        *b_itov4out;   //!
   TBranch        *b_ecHMS_Angle;   //!
   TBranch        *b_ecP_HMS;   //!
   TBranch        *b_ecQ1_Set_Current;   //!
   TBranch        *b_ecQ2_I_True;   //!
   TBranch        *b_ecQ2_Set_Current;   //!
   TBranch        *b_ecQ2_I_True;   //!
   TBranch        *b_ecQ3_Set_Current;   //!
   TBranch        *b_ecQ3_I_True;   //!
   TBranch        *b_ecDI_B_Set_NMR;   //!
   TBranch        *b_ecDI_B_True_NMR;   //!
   TBranch        *b_IPM3H07A_XRAW;   //!
   TBranch        *b_IPM3H07A_YRAW;   //!
   TBranch        *b_IPM3H07B_XRAW;   //!
   TBranch        *b_IPM3H07B_YRAW;   //!
   TBranch        *b_IPM3H07C_XRAW;   //!
   TBranch        *b_IPM3H07C_YRAW;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_1;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_2;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_3;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_4;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_5;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_6;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_7;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_8;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_9;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_10;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_11;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_12;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_13;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_14;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_15;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_16;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_17;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_18;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_19;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_20;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_21;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_22;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_23;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_24;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_25;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_26;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_27;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_28;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_29;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_30;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_31;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_32;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_33;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_34;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_35;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_36;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_37;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_38;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_39;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_40;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_41;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_42;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_43;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_44;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_45;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_46;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_47;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_48;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_49;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_50;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_51;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_52;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_53;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_54;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_55;   //!
   TBranch        *b_hcnps_intlk_cz_t_back_56;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_1;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_2;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_3;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_4;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_5;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_6;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_7;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_8;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_9;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_10;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_11;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_12;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_13;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_14;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_15;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_16;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_17;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_18;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_19;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_20;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_21;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_22;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_23;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_24;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_25;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_26;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_27;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_28;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_29;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_30;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_31;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_32;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_33;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_34;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_35;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_36;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_37;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_38;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_39;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_40;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_41;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_42;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_43;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_44;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_45;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_46;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_47;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_48;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_49;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_50;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_51;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_52;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_53;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_54;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_55;   //!
   TBranch        *b_hcnps_intlk_cz_t_front_56;   //!
   TBranch        *b_hcnps_intlk_chiller_CZ_set_temp;   //!
   TBranch        *b_hcnps_intlk_chiller_EZ_set_temp;   //!
   TBranch        *b_hcnps_intlk_chiller_CZ_read_chiller_temp;   //!
   TBranch        *b_hcnps_intlk_chiller_EZ_read_chiller_temp;   //!
   TBranch        *b_hcnps_intlk_chiller_CZ_read_set_temp;   //!
   TBranch        *b_hcnps_intlk_chiller_EZ_read_set_temp;   //!
   TBranch        *b_Event_Branch_fEvtHdr_fEvtTime;   //!
   TBranch        *b_Event_Branch_fEvtHdr_fEvtNum;   //!
   TBranch        *b_Event_Branch_fEvtHdr_fEvtType;   //!
   TBranch        *b_Event_Branch_fEvtHdr_fEvtLen;   //!
   TBranch        *b_Event_Branch_fEvtHdr_fHelicity;   //!
   TBranch        *b_Event_Branch_fEvtHdr_fTrigBits;   //!
   TBranch        *b_Event_Branch_fEvtHdr_fRun;   //!

   online(TTree *tree=0);
   virtual ~online();
   virtual Int_t    Cut(Long64_t entry);
   virtual Int_t    GetEntry(Long64_t entry);
   virtual Long64_t LoadTree(Long64_t entry);
   virtual void     Init(TTree *tree);
   virtual void     Loop();
   virtual Bool_t   Notify();
   virtual void     Show(Long64_t entry = -1);
};

#endif

#ifdef online_cxx
online::online(TTree *tree) : fChain(0) 
{
// if parameter tree is not specified (or zero), connect the file
// used to generate this class and read the Tree.
   if (tree == 0) {
      TFile *f = (TFile*)gROOT->GetListOfFiles()->FindObject("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_4016_1_-1.root_2nd");
      if (!f || !f->IsOpen()) {
         f = new TFile("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_4016_1_-1.root_2nd");
      }
      f->GetObject("T",tree);

   }
   Init(tree);
}

online::~online()
{
   if (!fChain) return;
   delete fChain->GetCurrentFile();
}

Int_t online::GetEntry(Long64_t entry)
{
// Read contents of entry.
   if (!fChain) return 0;
   return fChain->GetEntry(entry);
}
Long64_t online::LoadTree(Long64_t entry)
{
// Set the environment to read one entry
   if (!fChain) return -5;
   Long64_t centry = fChain->LoadTree(entry);
   if (centry < 0) return centry;
   if (fChain->GetTreeNumber() != fCurrent) {
      fCurrent = fChain->GetTreeNumber();
      Notify();
   }
   return centry;
}

void online::Init(TTree *tree)
{
   // The Init() function is called when the selector needs to initialize
   // a new tree or chain. Typically here the branch addresses and branch
   // pointers of the tree will be set.
   // It is normally not necessary to make changes to the generated
   // code, but the routine can be extended by the user if needed.
   // Init() will be called many times when running on PROOF
   // (once per file to be processed).

   // Set branch addresses and branch pointers
   if (!tree) return;
   fChain = tree;
   fCurrent = -1;
   fChain->SetMakeClass(1);

   fChain->SetBranchAddress("FRXAraw_V", &FRXAraw_V, &b_FRXAraw_V);
   fChain->SetBranchAddress("FRXBraw_V", &FRXBraw_V, &b_FRXBraw_V);
   fChain->SetBranchAddress("FRYAraw_V", &FRYAraw_V, &b_FRYAraw_V);
   fChain->SetBranchAddress("FRYBraw_V", &FRYBraw_V, &b_FRYBraw_V);
   fChain->SetBranchAddress("Ndata.H.dc.1u1.dist", &Ndata_H_dc_1u1_dist, &b_Ndata_H_dc_1u1_dist);
   fChain->SetBranchAddress("H.dc.1u1.dist", H_dc_1u1_dist, &b_H_dc_1u1_dist);
   fChain->SetBranchAddress("Ndata.H.dc.1u1.pos", &Ndata_H_dc_1u1_pos, &b_Ndata_H_dc_1u1_pos);
   fChain->SetBranchAddress("H.dc.1u1.pos", H_dc_1u1_pos, &b_H_dc_1u1_pos);
   fChain->SetBranchAddress("Ndata.H.dc.1u1.raw.wirenum", &Ndata_H_dc_1u1_raw_wirenum, &b_Ndata_H_dc_1u1_raw_wirenum);
   fChain->SetBranchAddress("H.dc.1u1.raw.wirenum", H_dc_1u1_raw_wirenum, &b_H_dc_1u1_raw_wirenum);
   fChain->SetBranchAddress("Ndata.H.dc.1u1.rawnorefcorrtdc", &Ndata_H_dc_1u1_rawnorefcorrtdc, &b_Ndata_H_dc_1u1_rawnorefcorrtdc);
   fChain->SetBranchAddress("H.dc.1u1.rawnorefcorrtdc", H_dc_1u1_rawnorefcorrtdc, &b_H_dc_1u1_rawnorefcorrtdc);
   fChain->SetBranchAddress("Ndata.H.dc.1u1.rawtdc", &Ndata_H_dc_1u1_rawtdc, &b_Ndata_H_dc_1u1_rawtdc);
   fChain->SetBranchAddress("H.dc.1u1.rawtdc", H_dc_1u1_rawtdc, &b_H_dc_1u1_rawtdc);
   fChain->SetBranchAddress("Ndata.H.dc.1u1.time", &Ndata_H_dc_1u1_time, &b_Ndata_H_dc_1u1_time);
   fChain->SetBranchAddress("H.dc.1u1.time", H_dc_1u1_time, &b_H_dc_1u1_time);
   fChain->SetBranchAddress("Ndata.H.dc.1u1.wirenum", &Ndata_H_dc_1u1_wirenum, &b_Ndata_H_dc_1u1_wirenum);
   fChain->SetBranchAddress("H.dc.1u1.wirenum", H_dc_1u1_wirenum, &b_H_dc_1u1_wirenum);
   fChain->SetBranchAddress("Ndata.H.dc.1u2.dist", &Ndata_H_dc_1u2_dist, &b_Ndata_H_dc_1u2_dist);
   fChain->SetBranchAddress("H.dc.1u2.dist", H_dc_1u2_dist, &b_H_dc_1u2_dist);
   fChain->SetBranchAddress("Ndata.H.dc.1u2.pos", &Ndata_H_dc_1u2_pos, &b_Ndata_H_dc_1u2_pos);
   fChain->SetBranchAddress("H.dc.1u2.pos", H_dc_1u2_pos, &b_H_dc_1u2_pos);
   fChain->SetBranchAddress("Ndata.H.dc.1u2.raw.wirenum", &Ndata_H_dc_1u2_raw_wirenum, &b_Ndata_H_dc_1u2_raw_wirenum);
   fChain->SetBranchAddress("H.dc.1u2.raw.wirenum", H_dc_1u2_raw_wirenum, &b_H_dc_1u2_raw_wirenum);
   fChain->SetBranchAddress("Ndata.H.dc.1u2.rawnorefcorrtdc", &Ndata_H_dc_1u2_rawnorefcorrtdc, &b_Ndata_H_dc_1u2_rawnorefcorrtdc);
   fChain->SetBranchAddress("H.dc.1u2.rawnorefcorrtdc", H_dc_1u2_rawnorefcorrtdc, &b_H_dc_1u2_rawnorefcorrtdc);
   fChain->SetBranchAddress("Ndata.H.dc.1u2.rawtdc", &Ndata_H_dc_1u2_rawtdc, &b_Ndata_H_dc_1u2_rawtdc);
   fChain->SetBranchAddress("H.dc.1u2.rawtdc", H_dc_1u2_rawtdc, &b_H_dc_1u2_rawtdc);
   fChain->SetBranchAddress("Ndata.H.dc.1u2.time", &Ndata_H_dc_1u2_time, &b_Ndata_H_dc_1u2_time);
   fChain->SetBranchAddress("H.dc.1u2.time", H_dc_1u2_time, &b_H_dc_1u2_time);
   fChain->SetBranchAddress("Ndata.H.dc.1u2.wirenum", &Ndata_H_dc_1u2_wirenum, &b_Ndata_H_dc_1u2_wirenum);
   fChain->SetBranchAddress("H.dc.1u2.wirenum", H_dc_1u2_wirenum, &b_H_dc_1u2_wirenum);
   fChain->SetBranchAddress("Ndata.H.dc.1v1.dist", &Ndata_H_dc_1v1_dist, &b_Ndata_H_dc_1v1_dist);
   fChain->SetBranchAddress("H.dc.1v1.dist", H_dc_1v1_dist, &b_H_dc_1v1_dist);
   fChain->SetBranchAddress("Ndata.H.dc.1v1.pos", &Ndata_H_dc_1v1_pos, &b_Ndata_H_dc_1v1_pos);
   fChain->SetBranchAddress("H.dc.1v1.pos", H_dc_1v1_pos, &b_H_dc_1v1_pos);
   fChain->SetBranchAddress("Ndata.H.dc.1v1.raw.wirenum", &Ndata_H_dc_1v1_raw_wirenum, &b_Ndata_H_dc_1v1_raw_wirenum);
   fChain->SetBranchAddress("H.dc.1v1.raw.wirenum", H_dc_1v1_raw_wirenum, &b_H_dc_1v1_raw_wirenum);
   fChain->SetBranchAddress("Ndata.H.dc.1v1.rawnorefcorrtdc", &Ndata_H_dc_1v1_rawnorefcorrtdc, &b_Ndata_H_dc_1v1_rawnorefcorrtdc);
   fChain->SetBranchAddress("H.dc.1v1.rawnorefcorrtdc", H_dc_1v1_rawnorefcorrtdc, &b_H_dc_1v1_rawnorefcorrtdc);
   fChain->SetBranchAddress("Ndata.H.dc.1v1.rawtdc", &Ndata_H_dc_1v1_rawtdc, &b_Ndata_H_dc_1v1_rawtdc);
   fChain->SetBranchAddress("H.dc.1v1.rawtdc", H_dc_1v1_rawtdc, &b_H_dc_1v1_rawtdc);
   fChain->SetBranchAddress("Ndata.H.dc.1v1.time", &Ndata_H_dc_1v1_time, &b_Ndata_H_dc_1v1_time);
   fChain->SetBranchAddress("H.dc.1v1.time", H_dc_1v1_time, &b_H_dc_1v1_time);
   fChain->SetBranchAddress("Ndata.H.dc.1v1.wirenum", &Ndata_H_dc_1v1_wirenum, &b_Ndata_H_dc_1v1_wirenum);
   fChain->SetBranchAddress("H.dc.1v1.wirenum", H_dc_1v1_wirenum, &b_H_dc_1v1_wirenum);
   fChain->SetBranchAddress("Ndata.H.dc.1v2.dist", &Ndata_H_dc_1v2_dist, &b_Ndata_H_dc_1v2_dist);
   fChain->SetBranchAddress("H.dc.1v2.dist", H_dc_1v2_dist, &b_H_dc_1v2_dist);
   fChain->SetBranchAddress("Ndata.H.dc.1v2.pos", &Ndata_H_dc_1v2_pos, &b_Ndata_H_dc_1v2_pos);
   fChain->SetBranchAddress("H.dc.1v2.pos", H_dc_1v2_pos, &b_H_dc_1v2_pos);
   fChain->SetBranchAddress("Ndata.H.dc.1v2.raw.wirenum", &Ndata_H_dc_1v2_raw_wirenum, &b_Ndata_H_dc_1v2_raw_wirenum);
   fChain->SetBranchAddress("H.dc.1v2.raw.wirenum", H_dc_1v2_raw_wirenum, &b_H_dc_1v2_raw_wirenum);
   fChain->SetBranchAddress("Ndata.H.dc.1v2.rawnorefcorrtdc", &Ndata_H_dc_1v2_rawnorefcorrtdc, &b_Ndata_H_dc_1v2_rawnorefcorrtdc);
   fChain->SetBranchAddress("H.dc.1v2.rawnorefcorrtdc", H_dc_1v2_rawnorefcorrtdc, &b_H_dc_1v2_rawnorefcorrtdc);
   fChain->SetBranchAddress("Ndata.H.dc.1v2.rawtdc", &Ndata_H_dc_1v2_rawtdc, &b_Ndata_H_dc_1v2_rawtdc);
   fChain->SetBranchAddress("H.dc.1v2.rawtdc", H_dc_1v2_rawtdc, &b_H_dc_1v2_rawtdc);
   fChain->SetBranchAddress("Ndata.H.dc.1v2.time", &Ndata_H_dc_1v2_time, &b_Ndata_H_dc_1v2_time);
   fChain->SetBranchAddress("H.dc.1v2.time", H_dc_1v2_time, &b_H_dc_1v2_time);
   fChain->SetBranchAddress("Ndata.H.dc.1v2.wirenum", &Ndata_H_dc_1v2_wirenum, &b_Ndata_H_dc_1v2_wirenum);
   fChain->SetBranchAddress("H.dc.1v2.wirenum", H_dc_1v2_wirenum, &b_H_dc_1v2_wirenum);
   fChain->SetBranchAddress("Ndata.H.dc.1x1.dist", &Ndata_H_dc_1x1_dist, &b_Ndata_H_dc_1x1_dist);
   fChain->SetBranchAddress("H.dc.1x1.dist", H_dc_1x1_dist, &b_H_dc_1x1_dist);
   fChain->SetBranchAddress("Ndata.H.dc.1x1.pos", &Ndata_H_dc_1x1_pos, &b_Ndata_H_dc_1x1_pos);
   fChain->SetBranchAddress("H.dc.1x1.pos", H_dc_1x1_pos, &b_H_dc_1x1_pos);
   fChain->SetBranchAddress("Ndata.H.dc.1x1.raw.wirenum", &Ndata_H_dc_1x1_raw_wirenum, &b_Ndata_H_dc_1x1_raw_wirenum);
   fChain->SetBranchAddress("H.dc.1x1.raw.wirenum", H_dc_1x1_raw_wirenum, &b_H_dc_1x1_raw_wirenum);
   fChain->SetBranchAddress("Ndata.H.dc.1x1.rawnorefcorrtdc", &Ndata_H_dc_1x1_rawnorefcorrtdc, &b_Ndata_H_dc_1x1_rawnorefcorrtdc);
   fChain->SetBranchAddress("H.dc.1x1.rawnorefcorrtdc", H_dc_1x1_rawnorefcorrtdc, &b_H_dc_1x1_rawnorefcorrtdc);
   fChain->SetBranchAddress("Ndata.H.dc.1x1.rawtdc", &Ndata_H_dc_1x1_rawtdc, &b_Ndata_H_dc_1x1_rawtdc);
   fChain->SetBranchAddress("H.dc.1x1.rawtdc", H_dc_1x1_rawtdc, &b_H_dc_1x1_rawtdc);
   fChain->SetBranchAddress("Ndata.H.dc.1x1.time", &Ndata_H_dc_1x1_time, &b_Ndata_H_dc_1x1_time);
   fChain->SetBranchAddress("H.dc.1x1.time", H_dc_1x1_time, &b_H_dc_1x1_time);
   fChain->SetBranchAddress("Ndata.H.dc.1x1.wirenum", &Ndata_H_dc_1x1_wirenum, &b_Ndata_H_dc_1x1_wirenum);
   fChain->SetBranchAddress("H.dc.1x1.wirenum", H_dc_1x1_wirenum, &b_H_dc_1x1_wirenum);
   fChain->SetBranchAddress("Ndata.H.dc.1x2.dist", &Ndata_H_dc_1x2_dist, &b_Ndata_H_dc_1x2_dist);
   fChain->SetBranchAddress("H.dc.1x2.dist", H_dc_1x2_dist, &b_H_dc_1x2_dist);
   fChain->SetBranchAddress("Ndata.H.dc.1x2.pos", &Ndata_H_dc_1x2_pos, &b_Ndata_H_dc_1x2_pos);
   fChain->SetBranchAddress("H.dc.1x2.pos", H_dc_1x2_pos, &b_H_dc_1x2_pos);
   fChain->SetBranchAddress("Ndata.H.dc.1x2.raw.wirenum", &Ndata_H_dc_1x2_raw_wirenum, &b_Ndata_H_dc_1x2_raw_wirenum);
   fChain->SetBranchAddress("H.dc.1x2.raw.wirenum", H_dc_1x2_raw_wirenum, &b_H_dc_1x2_raw_wirenum);
   fChain->SetBranchAddress("Ndata.H.dc.1x2.rawnorefcorrtdc", &Ndata_H_dc_1x2_rawnorefcorrtdc, &b_Ndata_H_dc_1x2_rawnorefcorrtdc);
   fChain->SetBranchAddress("H.dc.1x2.rawnorefcorrtdc", H_dc_1x2_rawnorefcorrtdc, &b_H_dc_1x2_rawnorefcorrtdc);
   fChain->SetBranchAddress("Ndata.H.dc.1x2.rawtdc", &Ndata_H_dc_1x2_rawtdc, &b_Ndata_H_dc_1x2_rawtdc);
   fChain->SetBranchAddress("H.dc.1x2.rawtdc", H_dc_1x2_rawtdc, &b_H_dc_1x2_rawtdc);
   fChain->SetBranchAddress("Ndata.H.dc.1x2.time", &Ndata_H_dc_1x2_time, &b_Ndata_H_dc_1x2_time);
   fChain->SetBranchAddress("H.dc.1x2.time", H_dc_1x2_time, &b_H_dc_1x2_time);
   fChain->SetBranchAddress("Ndata.H.dc.1x2.wirenum", &Ndata_H_dc_1x2_wirenum, &b_Ndata_H_dc_1x2_wirenum);
   fChain->SetBranchAddress("H.dc.1x2.wirenum", H_dc_1x2_wirenum, &b_H_dc_1x2_wirenum);
   fChain->SetBranchAddress("Ndata.H.dc.2u1.dist", &Ndata_H_dc_2u1_dist, &b_Ndata_H_dc_2u1_dist);
   fChain->SetBranchAddress("H.dc.2u1.dist", H_dc_2u1_dist, &b_H_dc_2u1_dist);
   fChain->SetBranchAddress("Ndata.H.dc.2u1.pos", &Ndata_H_dc_2u1_pos, &b_Ndata_H_dc_2u1_pos);
   fChain->SetBranchAddress("H.dc.2u1.pos", H_dc_2u1_pos, &b_H_dc_2u1_pos);
   fChain->SetBranchAddress("Ndata.H.dc.2u1.raw.wirenum", &Ndata_H_dc_2u1_raw_wirenum, &b_Ndata_H_dc_2u1_raw_wirenum);
   fChain->SetBranchAddress("H.dc.2u1.raw.wirenum", H_dc_2u1_raw_wirenum, &b_H_dc_2u1_raw_wirenum);
   fChain->SetBranchAddress("Ndata.H.dc.2u1.rawnorefcorrtdc", &Ndata_H_dc_2u1_rawnorefcorrtdc, &b_Ndata_H_dc_2u1_rawnorefcorrtdc);
   fChain->SetBranchAddress("H.dc.2u1.rawnorefcorrtdc", H_dc_2u1_rawnorefcorrtdc, &b_H_dc_2u1_rawnorefcorrtdc);
   fChain->SetBranchAddress("Ndata.H.dc.2u1.rawtdc", &Ndata_H_dc_2u1_rawtdc, &b_Ndata_H_dc_2u1_rawtdc);
   fChain->SetBranchAddress("H.dc.2u1.rawtdc", H_dc_2u1_rawtdc, &b_H_dc_2u1_rawtdc);
   fChain->SetBranchAddress("Ndata.H.dc.2u1.time", &Ndata_H_dc_2u1_time, &b_Ndata_H_dc_2u1_time);
   fChain->SetBranchAddress("H.dc.2u1.time", H_dc_2u1_time, &b_H_dc_2u1_time);
   fChain->SetBranchAddress("Ndata.H.dc.2u1.wirenum", &Ndata_H_dc_2u1_wirenum, &b_Ndata_H_dc_2u1_wirenum);
   fChain->SetBranchAddress("H.dc.2u1.wirenum", H_dc_2u1_wirenum, &b_H_dc_2u1_wirenum);
   fChain->SetBranchAddress("Ndata.H.dc.2u2.dist", &Ndata_H_dc_2u2_dist, &b_Ndata_H_dc_2u2_dist);
   fChain->SetBranchAddress("H.dc.2u2.dist", H_dc_2u2_dist, &b_H_dc_2u2_dist);
   fChain->SetBranchAddress("Ndata.H.dc.2u2.pos", &Ndata_H_dc_2u2_pos, &b_Ndata_H_dc_2u2_pos);
   fChain->SetBranchAddress("H.dc.2u2.pos", H_dc_2u2_pos, &b_H_dc_2u2_pos);
   fChain->SetBranchAddress("Ndata.H.dc.2u2.raw.wirenum", &Ndata_H_dc_2u2_raw_wirenum, &b_Ndata_H_dc_2u2_raw_wirenum);
   fChain->SetBranchAddress("H.dc.2u2.raw.wirenum", H_dc_2u2_raw_wirenum, &b_H_dc_2u2_raw_wirenum);
   fChain->SetBranchAddress("Ndata.H.dc.2u2.rawnorefcorrtdc", &Ndata_H_dc_2u2_rawnorefcorrtdc, &b_Ndata_H_dc_2u2_rawnorefcorrtdc);
   fChain->SetBranchAddress("H.dc.2u2.rawnorefcorrtdc", H_dc_2u2_rawnorefcorrtdc, &b_H_dc_2u2_rawnorefcorrtdc);
   fChain->SetBranchAddress("Ndata.H.dc.2u2.rawtdc", &Ndata_H_dc_2u2_rawtdc, &b_Ndata_H_dc_2u2_rawtdc);
   fChain->SetBranchAddress("H.dc.2u2.rawtdc", H_dc_2u2_rawtdc, &b_H_dc_2u2_rawtdc);
   fChain->SetBranchAddress("Ndata.H.dc.2u2.time", &Ndata_H_dc_2u2_time, &b_Ndata_H_dc_2u2_time);
   fChain->SetBranchAddress("H.dc.2u2.time", H_dc_2u2_time, &b_H_dc_2u2_time);
   fChain->SetBranchAddress("Ndata.H.dc.2u2.wirenum", &Ndata_H_dc_2u2_wirenum, &b_Ndata_H_dc_2u2_wirenum);
   fChain->SetBranchAddress("H.dc.2u2.wirenum", H_dc_2u2_wirenum, &b_H_dc_2u2_wirenum);
   fChain->SetBranchAddress("Ndata.H.dc.2v1.dist", &Ndata_H_dc_2v1_dist, &b_Ndata_H_dc_2v1_dist);
   fChain->SetBranchAddress("H.dc.2v1.dist", H_dc_2v1_dist, &b_H_dc_2v1_dist);
   fChain->SetBranchAddress("Ndata.H.dc.2v1.pos", &Ndata_H_dc_2v1_pos, &b_Ndata_H_dc_2v1_pos);
   fChain->SetBranchAddress("H.dc.2v1.pos", H_dc_2v1_pos, &b_H_dc_2v1_pos);
   fChain->SetBranchAddress("Ndata.H.dc.2v1.raw.wirenum", &Ndata_H_dc_2v1_raw_wirenum, &b_Ndata_H_dc_2v1_raw_wirenum);
   fChain->SetBranchAddress("H.dc.2v1.raw.wirenum", H_dc_2v1_raw_wirenum, &b_H_dc_2v1_raw_wirenum);
   fChain->SetBranchAddress("Ndata.H.dc.2v1.rawnorefcorrtdc", &Ndata_H_dc_2v1_rawnorefcorrtdc, &b_Ndata_H_dc_2v1_rawnorefcorrtdc);
   fChain->SetBranchAddress("H.dc.2v1.rawnorefcorrtdc", H_dc_2v1_rawnorefcorrtdc, &b_H_dc_2v1_rawnorefcorrtdc);
   fChain->SetBranchAddress("Ndata.H.dc.2v1.rawtdc", &Ndata_H_dc_2v1_rawtdc, &b_Ndata_H_dc_2v1_rawtdc);
   fChain->SetBranchAddress("H.dc.2v1.rawtdc", H_dc_2v1_rawtdc, &b_H_dc_2v1_rawtdc);
   fChain->SetBranchAddress("Ndata.H.dc.2v1.time", &Ndata_H_dc_2v1_time, &b_Ndata_H_dc_2v1_time);
   fChain->SetBranchAddress("H.dc.2v1.time", H_dc_2v1_time, &b_H_dc_2v1_time);
   fChain->SetBranchAddress("Ndata.H.dc.2v1.wirenum", &Ndata_H_dc_2v1_wirenum, &b_Ndata_H_dc_2v1_wirenum);
   fChain->SetBranchAddress("H.dc.2v1.wirenum", H_dc_2v1_wirenum, &b_H_dc_2v1_wirenum);
   fChain->SetBranchAddress("Ndata.H.dc.2v2.dist", &Ndata_H_dc_2v2_dist, &b_Ndata_H_dc_2v2_dist);
   fChain->SetBranchAddress("H.dc.2v2.dist", H_dc_2v2_dist, &b_H_dc_2v2_dist);
   fChain->SetBranchAddress("Ndata.H.dc.2v2.pos", &Ndata_H_dc_2v2_pos, &b_Ndata_H_dc_2v2_pos);
   fChain->SetBranchAddress("H.dc.2v2.pos", H_dc_2v2_pos, &b_H_dc_2v2_pos);
   fChain->SetBranchAddress("Ndata.H.dc.2v2.raw.wirenum", &Ndata_H_dc_2v2_raw_wirenum, &b_Ndata_H_dc_2v2_raw_wirenum);
   fChain->SetBranchAddress("H.dc.2v2.raw.wirenum", H_dc_2v2_raw_wirenum, &b_H_dc_2v2_raw_wirenum);
   fChain->SetBranchAddress("Ndata.H.dc.2v2.rawnorefcorrtdc", &Ndata_H_dc_2v2_rawnorefcorrtdc, &b_Ndata_H_dc_2v2_rawnorefcorrtdc);
   fChain->SetBranchAddress("H.dc.2v2.rawnorefcorrtdc", H_dc_2v2_rawnorefcorrtdc, &b_H_dc_2v2_rawnorefcorrtdc);
   fChain->SetBranchAddress("Ndata.H.dc.2v2.rawtdc", &Ndata_H_dc_2v2_rawtdc, &b_Ndata_H_dc_2v2_rawtdc);
   fChain->SetBranchAddress("H.dc.2v2.rawtdc", H_dc_2v2_rawtdc, &b_H_dc_2v2_rawtdc);
   fChain->SetBranchAddress("Ndata.H.dc.2v2.time", &Ndata_H_dc_2v2_time, &b_Ndata_H_dc_2v2_time);
   fChain->SetBranchAddress("H.dc.2v2.time", H_dc_2v2_time, &b_H_dc_2v2_time);
   fChain->SetBranchAddress("Ndata.H.dc.2v2.wirenum", &Ndata_H_dc_2v2_wirenum, &b_Ndata_H_dc_2v2_wirenum);
   fChain->SetBranchAddress("H.dc.2v2.wirenum", H_dc_2v2_wirenum, &b_H_dc_2v2_wirenum);
   fChain->SetBranchAddress("Ndata.H.dc.2x1.dist", &Ndata_H_dc_2x1_dist, &b_Ndata_H_dc_2x1_dist);
   fChain->SetBranchAddress("H.dc.2x1.dist", H_dc_2x1_dist, &b_H_dc_2x1_dist);
   fChain->SetBranchAddress("Ndata.H.dc.2x1.pos", &Ndata_H_dc_2x1_pos, &b_Ndata_H_dc_2x1_pos);
   fChain->SetBranchAddress("H.dc.2x1.pos", H_dc_2x1_pos, &b_H_dc_2x1_pos);
   fChain->SetBranchAddress("Ndata.H.dc.2x1.raw.wirenum", &Ndata_H_dc_2x1_raw_wirenum, &b_Ndata_H_dc_2x1_raw_wirenum);
   fChain->SetBranchAddress("H.dc.2x1.raw.wirenum", H_dc_2x1_raw_wirenum, &b_H_dc_2x1_raw_wirenum);
   fChain->SetBranchAddress("Ndata.H.dc.2x1.rawnorefcorrtdc", &Ndata_H_dc_2x1_rawnorefcorrtdc, &b_Ndata_H_dc_2x1_rawnorefcorrtdc);
   fChain->SetBranchAddress("H.dc.2x1.rawnorefcorrtdc", H_dc_2x1_rawnorefcorrtdc, &b_H_dc_2x1_rawnorefcorrtdc);
   fChain->SetBranchAddress("Ndata.H.dc.2x1.rawtdc", &Ndata_H_dc_2x1_rawtdc, &b_Ndata_H_dc_2x1_rawtdc);
   fChain->SetBranchAddress("H.dc.2x1.rawtdc", H_dc_2x1_rawtdc, &b_H_dc_2x1_rawtdc);
   fChain->SetBranchAddress("Ndata.H.dc.2x1.time", &Ndata_H_dc_2x1_time, &b_Ndata_H_dc_2x1_time);
   fChain->SetBranchAddress("H.dc.2x1.time", H_dc_2x1_time, &b_H_dc_2x1_time);
   fChain->SetBranchAddress("Ndata.H.dc.2x1.wirenum", &Ndata_H_dc_2x1_wirenum, &b_Ndata_H_dc_2x1_wirenum);
   fChain->SetBranchAddress("H.dc.2x1.wirenum", H_dc_2x1_wirenum, &b_H_dc_2x1_wirenum);
   fChain->SetBranchAddress("Ndata.H.dc.2x2.dist", &Ndata_H_dc_2x2_dist, &b_Ndata_H_dc_2x2_dist);
   fChain->SetBranchAddress("H.dc.2x2.dist", H_dc_2x2_dist, &b_H_dc_2x2_dist);
   fChain->SetBranchAddress("Ndata.H.dc.2x2.pos", &Ndata_H_dc_2x2_pos, &b_Ndata_H_dc_2x2_pos);
   fChain->SetBranchAddress("H.dc.2x2.pos", H_dc_2x2_pos, &b_H_dc_2x2_pos);
   fChain->SetBranchAddress("Ndata.H.dc.2x2.raw.wirenum", &Ndata_H_dc_2x2_raw_wirenum, &b_Ndata_H_dc_2x2_raw_wirenum);
   fChain->SetBranchAddress("H.dc.2x2.raw.wirenum", H_dc_2x2_raw_wirenum, &b_H_dc_2x2_raw_wirenum);
   fChain->SetBranchAddress("Ndata.H.dc.2x2.rawnorefcorrtdc", &Ndata_H_dc_2x2_rawnorefcorrtdc, &b_Ndata_H_dc_2x2_rawnorefcorrtdc);
   fChain->SetBranchAddress("H.dc.2x2.rawnorefcorrtdc", H_dc_2x2_rawnorefcorrtdc, &b_H_dc_2x2_rawnorefcorrtdc);
   fChain->SetBranchAddress("Ndata.H.dc.2x2.rawtdc", &Ndata_H_dc_2x2_rawtdc, &b_Ndata_H_dc_2x2_rawtdc);
   fChain->SetBranchAddress("H.dc.2x2.rawtdc", H_dc_2x2_rawtdc, &b_H_dc_2x2_rawtdc);
   fChain->SetBranchAddress("Ndata.H.dc.2x2.time", &Ndata_H_dc_2x2_time, &b_Ndata_H_dc_2x2_time);
   fChain->SetBranchAddress("H.dc.2x2.time", H_dc_2x2_time, &b_H_dc_2x2_time);
   fChain->SetBranchAddress("Ndata.H.dc.2x2.wirenum", &Ndata_H_dc_2x2_wirenum, &b_Ndata_H_dc_2x2_wirenum);
   fChain->SetBranchAddress("H.dc.2x2.wirenum", H_dc_2x2_wirenum, &b_H_dc_2x2_wirenum);
   fChain->SetBranchAddress("Ndata.H.dc.Ch1.UX_posx", &Ndata_H_dc_Ch1_UX_posx, &b_Ndata_H_dc_Ch1_UX_posx);
   fChain->SetBranchAddress("H.dc.Ch1.UX_posx", &H_dc_Ch1_UX_posx, &b_H_dc_Ch1_UX_posx);
   fChain->SetBranchAddress("Ndata.H.dc.Ch1.UX_posy", &Ndata_H_dc_Ch1_UX_posy, &b_Ndata_H_dc_Ch1_UX_posy);
   fChain->SetBranchAddress("H.dc.Ch1.UX_posy", &H_dc_Ch1_UX_posy, &b_H_dc_Ch1_UX_posy);
   fChain->SetBranchAddress("Ndata.H.dc.Ch1.U_pos", &Ndata_H_dc_Ch1_U_pos, &b_Ndata_H_dc_Ch1_U_pos);
   fChain->SetBranchAddress("H.dc.Ch1.U_pos", &H_dc_Ch1_U_pos, &b_H_dc_Ch1_U_pos);
   fChain->SetBranchAddress("Ndata.H.dc.Ch1.VX_posx", &Ndata_H_dc_Ch1_VX_posx, &b_Ndata_H_dc_Ch1_VX_posx);
   fChain->SetBranchAddress("H.dc.Ch1.VX_posx", &H_dc_Ch1_VX_posx, &b_H_dc_Ch1_VX_posx);
   fChain->SetBranchAddress("Ndata.H.dc.Ch1.VX_posy", &Ndata_H_dc_Ch1_VX_posy, &b_Ndata_H_dc_Ch1_VX_posy);
   fChain->SetBranchAddress("H.dc.Ch1.VX_posy", &H_dc_Ch1_VX_posy, &b_H_dc_Ch1_VX_posy);
   fChain->SetBranchAddress("Ndata.H.dc.Ch1.V_pos", &Ndata_H_dc_Ch1_V_pos, &b_Ndata_H_dc_Ch1_V_pos);
   fChain->SetBranchAddress("H.dc.Ch1.V_pos", &H_dc_Ch1_V_pos, &b_H_dc_Ch1_V_pos);
   fChain->SetBranchAddress("Ndata.H.dc.Ch1.X_pos", &Ndata_H_dc_Ch1_X_pos, &b_Ndata_H_dc_Ch1_X_pos);
   fChain->SetBranchAddress("H.dc.Ch1.X_pos", &H_dc_Ch1_X_pos, &b_H_dc_Ch1_X_pos);
   fChain->SetBranchAddress("Ndata.H.dc.Ch1.ncombos", &Ndata_H_dc_Ch1_ncombos, &b_Ndata_H_dc_Ch1_ncombos);
   fChain->SetBranchAddress("H.dc.Ch1.ncombos", H_dc_Ch1_ncombos, &b_H_dc_Ch1_ncombos);
   fChain->SetBranchAddress("Ndata.H.dc.Ch1.sp_nhits", &Ndata_H_dc_Ch1_sp_nhits, &b_Ndata_H_dc_Ch1_sp_nhits);
   fChain->SetBranchAddress("H.dc.Ch1.sp_nhits", H_dc_Ch1_sp_nhits, &b_H_dc_Ch1_sp_nhits);
   fChain->SetBranchAddress("Ndata.H.dc.Ch1.sphit", &Ndata_H_dc_Ch1_sphit, &b_Ndata_H_dc_Ch1_sphit);
   fChain->SetBranchAddress("H.dc.Ch1.sphit", H_dc_Ch1_sphit, &b_H_dc_Ch1_sphit);
   fChain->SetBranchAddress("Ndata.H.dc.Ch1.sphit_index", &Ndata_H_dc_Ch1_sphit_index, &b_Ndata_H_dc_Ch1_sphit_index);
   fChain->SetBranchAddress("H.dc.Ch1.sphit_index", H_dc_Ch1_sphit_index, &b_H_dc_Ch1_sphit_index);
   fChain->SetBranchAddress("Ndata.H.dc.Ch1.stub_x", &Ndata_H_dc_Ch1_stub_x, &b_Ndata_H_dc_Ch1_stub_x);
   fChain->SetBranchAddress("H.dc.Ch1.stub_x", H_dc_Ch1_stub_x, &b_H_dc_Ch1_stub_x);
   fChain->SetBranchAddress("Ndata.H.dc.Ch1.stub_xp", &Ndata_H_dc_Ch1_stub_xp, &b_Ndata_H_dc_Ch1_stub_xp);
   fChain->SetBranchAddress("H.dc.Ch1.stub_xp", H_dc_Ch1_stub_xp, &b_H_dc_Ch1_stub_xp);
   fChain->SetBranchAddress("Ndata.H.dc.Ch1.stub_y", &Ndata_H_dc_Ch1_stub_y, &b_Ndata_H_dc_Ch1_stub_y);
   fChain->SetBranchAddress("H.dc.Ch1.stub_y", H_dc_Ch1_stub_y, &b_H_dc_Ch1_stub_y);
   fChain->SetBranchAddress("Ndata.H.dc.Ch1.stub_yp", &Ndata_H_dc_Ch1_stub_yp, &b_Ndata_H_dc_Ch1_stub_yp);
   fChain->SetBranchAddress("H.dc.Ch1.stub_yp", H_dc_Ch1_stub_yp, &b_H_dc_Ch1_stub_yp);
   fChain->SetBranchAddress("Ndata.H.dc.Ch2.UX_posx", &Ndata_H_dc_Ch2_UX_posx, &b_Ndata_H_dc_Ch2_UX_posx);
   fChain->SetBranchAddress("H.dc.Ch2.UX_posx", &H_dc_Ch2_UX_posx, &b_H_dc_Ch2_UX_posx);
   fChain->SetBranchAddress("Ndata.H.dc.Ch2.UX_posy", &Ndata_H_dc_Ch2_UX_posy, &b_Ndata_H_dc_Ch2_UX_posy);
   fChain->SetBranchAddress("H.dc.Ch2.UX_posy", &H_dc_Ch2_UX_posy, &b_H_dc_Ch2_UX_posy);
   fChain->SetBranchAddress("Ndata.H.dc.Ch2.U_pos", &Ndata_H_dc_Ch2_U_pos, &b_Ndata_H_dc_Ch2_U_pos);
   fChain->SetBranchAddress("H.dc.Ch2.U_pos", &H_dc_Ch2_U_pos, &b_H_dc_Ch2_U_pos);
   fChain->SetBranchAddress("Ndata.H.dc.Ch2.VX_posx", &Ndata_H_dc_Ch2_VX_posx, &b_Ndata_H_dc_Ch2_VX_posx);
   fChain->SetBranchAddress("H.dc.Ch2.VX_posx", &H_dc_Ch2_VX_posx, &b_H_dc_Ch2_VX_posx);
   fChain->SetBranchAddress("Ndata.H.dc.Ch2.VX_posy", &Ndata_H_dc_Ch2_VX_posy, &b_Ndata_H_dc_Ch2_VX_posy);
   fChain->SetBranchAddress("H.dc.Ch2.VX_posy", &H_dc_Ch2_VX_posy, &b_H_dc_Ch2_VX_posy);
   fChain->SetBranchAddress("Ndata.H.dc.Ch2.V_pos", &Ndata_H_dc_Ch2_V_pos, &b_Ndata_H_dc_Ch2_V_pos);
   fChain->SetBranchAddress("H.dc.Ch2.V_pos", &H_dc_Ch2_V_pos, &b_H_dc_Ch2_V_pos);
   fChain->SetBranchAddress("Ndata.H.dc.Ch2.X_pos", &Ndata_H_dc_Ch2_X_pos, &b_Ndata_H_dc_Ch2_X_pos);
   fChain->SetBranchAddress("H.dc.Ch2.X_pos", &H_dc_Ch2_X_pos, &b_H_dc_Ch2_X_pos);
   fChain->SetBranchAddress("Ndata.H.dc.Ch2.ncombos", &Ndata_H_dc_Ch2_ncombos, &b_Ndata_H_dc_Ch2_ncombos);
   fChain->SetBranchAddress("H.dc.Ch2.ncombos", H_dc_Ch2_ncombos, &b_H_dc_Ch2_ncombos);
   fChain->SetBranchAddress("Ndata.H.dc.Ch2.sp_nhits", &Ndata_H_dc_Ch2_sp_nhits, &b_Ndata_H_dc_Ch2_sp_nhits);
   fChain->SetBranchAddress("H.dc.Ch2.sp_nhits", H_dc_Ch2_sp_nhits, &b_H_dc_Ch2_sp_nhits);
   fChain->SetBranchAddress("Ndata.H.dc.Ch2.sphit", &Ndata_H_dc_Ch2_sphit, &b_Ndata_H_dc_Ch2_sphit);
   fChain->SetBranchAddress("H.dc.Ch2.sphit", H_dc_Ch2_sphit, &b_H_dc_Ch2_sphit);
   fChain->SetBranchAddress("Ndata.H.dc.Ch2.sphit_index", &Ndata_H_dc_Ch2_sphit_index, &b_Ndata_H_dc_Ch2_sphit_index);
   fChain->SetBranchAddress("H.dc.Ch2.sphit_index", H_dc_Ch2_sphit_index, &b_H_dc_Ch2_sphit_index);
   fChain->SetBranchAddress("Ndata.H.dc.Ch2.stub_x", &Ndata_H_dc_Ch2_stub_x, &b_Ndata_H_dc_Ch2_stub_x);
   fChain->SetBranchAddress("H.dc.Ch2.stub_x", H_dc_Ch2_stub_x, &b_H_dc_Ch2_stub_x);
   fChain->SetBranchAddress("Ndata.H.dc.Ch2.stub_xp", &Ndata_H_dc_Ch2_stub_xp, &b_Ndata_H_dc_Ch2_stub_xp);
   fChain->SetBranchAddress("H.dc.Ch2.stub_xp", H_dc_Ch2_stub_xp, &b_H_dc_Ch2_stub_xp);
   fChain->SetBranchAddress("Ndata.H.dc.Ch2.stub_y", &Ndata_H_dc_Ch2_stub_y, &b_Ndata_H_dc_Ch2_stub_y);
   fChain->SetBranchAddress("H.dc.Ch2.stub_y", H_dc_Ch2_stub_y, &b_H_dc_Ch2_stub_y);
   fChain->SetBranchAddress("Ndata.H.dc.Ch2.stub_yp", &Ndata_H_dc_Ch2_stub_yp, &b_Ndata_H_dc_Ch2_stub_yp);
   fChain->SetBranchAddress("H.dc.Ch2.stub_yp", H_dc_Ch2_stub_yp, &b_H_dc_Ch2_stub_yp);
   fChain->SetBranchAddress("Ndata.H.dc.dist_best", &Ndata_H_dc_dist_best, &b_Ndata_H_dc_dist_best);
   fChain->SetBranchAddress("H.dc.dist_best", H_dc_dist_best, &b_H_dc_dist_best);
   fChain->SetBranchAddress("Ndata.H.dc.lr_best", &Ndata_H_dc_lr_best, &b_Ndata_H_dc_lr_best);
   fChain->SetBranchAddress("H.dc.lr_best", H_dc_lr_best, &b_H_dc_lr_best);
   fChain->SetBranchAddress("Ndata.H.dc.pos_best", &Ndata_H_dc_pos_best, &b_Ndata_H_dc_pos_best);
   fChain->SetBranchAddress("H.dc.pos_best", H_dc_pos_best, &b_H_dc_pos_best);
   fChain->SetBranchAddress("Ndata.H.dc.residual", &Ndata_H_dc_residual, &b_Ndata_H_dc_residual);
   fChain->SetBranchAddress("H.dc.residual", H_dc_residual, &b_H_dc_residual);
   fChain->SetBranchAddress("Ndata.H.dc.residualExclPlane", &Ndata_H_dc_residualExclPlane, &b_Ndata_H_dc_residualExclPlane);
   fChain->SetBranchAddress("H.dc.residualExclPlane", H_dc_residualExclPlane, &b_H_dc_residualExclPlane);
   fChain->SetBranchAddress("Ndata.H.dc.track_chisq", &Ndata_H_dc_track_chisq, &b_Ndata_H_dc_track_chisq);
   fChain->SetBranchAddress("H.dc.track_chisq", H_dc_track_chisq, &b_H_dc_track_chisq);
   fChain->SetBranchAddress("Ndata.H.dc.track_nhits", &Ndata_H_dc_track_nhits, &b_Ndata_H_dc_track_nhits);
   fChain->SetBranchAddress("H.dc.track_nhits", H_dc_track_nhits, &b_H_dc_track_nhits);
   fChain->SetBranchAddress("Ndata.H.dc.track_nsp", &Ndata_H_dc_track_nsp, &b_Ndata_H_dc_track_nsp);
   fChain->SetBranchAddress("H.dc.track_nsp", H_dc_track_nsp, &b_H_dc_track_nsp);
   fChain->SetBranchAddress("Ndata.H.dc.track_sp1ID", &Ndata_H_dc_track_sp1ID, &b_Ndata_H_dc_track_sp1ID);
   fChain->SetBranchAddress("H.dc.track_sp1ID", H_dc_track_sp1ID, &b_H_dc_track_sp1ID);
   fChain->SetBranchAddress("Ndata.H.dc.track_sp2ID", &Ndata_H_dc_track_sp2ID, &b_Ndata_H_dc_track_sp2ID);
   fChain->SetBranchAddress("H.dc.track_sp2ID", H_dc_track_sp2ID, &b_H_dc_track_sp2ID);
   fChain->SetBranchAddress("Ndata.H.dc.wireHitDid", &Ndata_H_dc_wireHitDid, &b_Ndata_H_dc_wireHitDid);
   fChain->SetBranchAddress("H.dc.wireHitDid", H_dc_wireHitDid, &b_H_dc_wireHitDid);
   fChain->SetBranchAddress("Ndata.H.dc.wireHitShould", &Ndata_H_dc_wireHitShould, &b_Ndata_H_dc_wireHitShould);
   fChain->SetBranchAddress("H.dc.wireHitShould", H_dc_wireHitShould, &b_H_dc_wireHitShould);
   fChain->SetBranchAddress("Ndata.H.dc.x", &Ndata_H_dc_x, &b_Ndata_H_dc_x);
   fChain->SetBranchAddress("H.dc.x", H_dc_x, &b_H_dc_x);
   fChain->SetBranchAddress("Ndata.H.dc.xp", &Ndata_H_dc_xp, &b_Ndata_H_dc_xp);
   fChain->SetBranchAddress("H.dc.xp", H_dc_xp, &b_H_dc_xp);
   fChain->SetBranchAddress("Ndata.H.dc.y", &Ndata_H_dc_y, &b_Ndata_H_dc_y);
   fChain->SetBranchAddress("H.dc.y", H_dc_y, &b_H_dc_y);
   fChain->SetBranchAddress("Ndata.H.dc.yp", &Ndata_H_dc_yp, &b_Ndata_H_dc_yp);
   fChain->SetBranchAddress("H.dc.yp", H_dc_yp, &b_H_dc_yp);
   fChain->SetBranchAddress("Ndata.NPS.cal.clusE", &Ndata_NPS_cal_clusE, &b_Ndata_NPS_cal_clusE);
   fChain->SetBranchAddress("NPS.cal.clusE", NPS_cal_clusE, &b_NPS_cal_clusE);
   fChain->SetBranchAddress("Ndata.NPS.cal.clusSize", &Ndata_NPS_cal_clusSize, &b_Ndata_NPS_cal_clusSize);
   fChain->SetBranchAddress("NPS.cal.clusSize", NPS_cal_clusSize, &b_NPS_cal_clusSize);
   fChain->SetBranchAddress("Ndata.NPS.cal.clusT", &Ndata_NPS_cal_clusT, &b_Ndata_NPS_cal_clusT);
   fChain->SetBranchAddress("NPS.cal.clusT", NPS_cal_clusT, &b_NPS_cal_clusT);
   fChain->SetBranchAddress("Ndata.NPS.cal.clusX", &Ndata_NPS_cal_clusX, &b_Ndata_NPS_cal_clusX);
   fChain->SetBranchAddress("NPS.cal.clusX", NPS_cal_clusX, &b_NPS_cal_clusX);
   fChain->SetBranchAddress("Ndata.NPS.cal.clusY", &Ndata_NPS_cal_clusY, &b_Ndata_NPS_cal_clusY);
   fChain->SetBranchAddress("NPS.cal.clusY", NPS_cal_clusY, &b_NPS_cal_clusY);
   fChain->SetBranchAddress("Ndata.NPS.cal.clusZ", &Ndata_NPS_cal_clusZ, &b_Ndata_NPS_cal_clusZ);
   fChain->SetBranchAddress("NPS.cal.clusZ", NPS_cal_clusZ, &b_NPS_cal_clusZ);
   fChain->SetBranchAddress("Ndata.NPS.cal.fly.block_clusterID", &Ndata_NPS_cal_fly_block_clusterID, &b_Ndata_NPS_cal_fly_block_clusterID);
   fChain->SetBranchAddress("NPS.cal.fly.block_clusterID", NPS_cal_fly_block_clusterID, &b_NPS_cal_fly_block_clusterID);
   fChain->SetBranchAddress("Ndata.NPS.cal.fly.e", &Ndata_NPS_cal_fly_e, &b_Ndata_NPS_cal_fly_e);
   fChain->SetBranchAddress("NPS.cal.fly.e", NPS_cal_fly_e, &b_NPS_cal_fly_e);
   fChain->SetBranchAddress("Ndata.NPS.cal.fly.goodAdcTdcDiffTime", &Ndata_NPS_cal_fly_goodAdcTdcDiffTime, &b_Ndata_NPS_cal_fly_goodAdcTdcDiffTime);
   fChain->SetBranchAddress("NPS.cal.fly.goodAdcTdcDiffTime", NPS_cal_fly_goodAdcTdcDiffTime, &b_NPS_cal_fly_goodAdcTdcDiffTime);
   fChain->SetBranchAddress("Ndata.NPS.cal.trk.mult", &Ndata_NPS_cal_trk_mult, &b_Ndata_NPS_cal_trk_mult);
   fChain->SetBranchAddress("NPS.cal.trk.mult", NPS_cal_trk_mult, &b_NPS_cal_trk_mult);
   fChain->SetBranchAddress("Ndata.NPS.cal.trk.p", &Ndata_NPS_cal_trk_p, &b_Ndata_NPS_cal_trk_p);
   fChain->SetBranchAddress("NPS.cal.trk.p", NPS_cal_trk_p, &b_NPS_cal_trk_p);
   fChain->SetBranchAddress("Ndata.NPS.cal.trk.px", &Ndata_NPS_cal_trk_px, &b_Ndata_NPS_cal_trk_px);
   fChain->SetBranchAddress("NPS.cal.trk.px", NPS_cal_trk_px, &b_NPS_cal_trk_px);
   fChain->SetBranchAddress("Ndata.NPS.cal.trk.py", &Ndata_NPS_cal_trk_py, &b_Ndata_NPS_cal_trk_py);
   fChain->SetBranchAddress("NPS.cal.trk.py", NPS_cal_trk_py, &b_NPS_cal_trk_py);
   fChain->SetBranchAddress("Ndata.NPS.cal.trk.pz", &Ndata_NPS_cal_trk_pz, &b_Ndata_NPS_cal_trk_pz);
   fChain->SetBranchAddress("NPS.cal.trk.pz", NPS_cal_trk_pz, &b_NPS_cal_trk_pz);
   fChain->SetBranchAddress("Ndata.NPS.cal.trk.x", &Ndata_NPS_cal_trk_x, &b_Ndata_NPS_cal_trk_x);
   fChain->SetBranchAddress("NPS.cal.trk.x", NPS_cal_trk_x, &b_NPS_cal_trk_x);
   fChain->SetBranchAddress("Ndata.NPS.cal.trk.y", &Ndata_NPS_cal_trk_y, &b_Ndata_NPS_cal_trk_y);
   fChain->SetBranchAddress("NPS.cal.trk.y", NPS_cal_trk_y, &b_NPS_cal_trk_y);
   fChain->SetBranchAddress("Ndata.NPS.cal.vtpClusE", &Ndata_NPS_cal_vtpClusE, &b_Ndata_NPS_cal_vtpClusE);
   fChain->SetBranchAddress("NPS.cal.vtpClusE", NPS_cal_vtpClusE, &b_NPS_cal_vtpClusE);
   fChain->SetBranchAddress("Ndata.NPS.cal.vtpClusSize", &Ndata_NPS_cal_vtpClusSize, &b_Ndata_NPS_cal_vtpClusSize);
   fChain->SetBranchAddress("NPS.cal.vtpClusSize", NPS_cal_vtpClusSize, &b_NPS_cal_vtpClusSize);
   fChain->SetBranchAddress("Ndata.NPS.cal.vtpClusTime", &Ndata_NPS_cal_vtpClusTime, &b_Ndata_NPS_cal_vtpClusTime);
   fChain->SetBranchAddress("NPS.cal.vtpClusTime", NPS_cal_vtpClusTime, &b_NPS_cal_vtpClusTime);
   fChain->SetBranchAddress("Ndata.NPS.cal.vtpClusX", &Ndata_NPS_cal_vtpClusX, &b_Ndata_NPS_cal_vtpClusX);
   fChain->SetBranchAddress("NPS.cal.vtpClusX", NPS_cal_vtpClusX, &b_NPS_cal_vtpClusX);
   fChain->SetBranchAddress("Ndata.NPS.cal.vtpClusY", &Ndata_NPS_cal_vtpClusY, &b_Ndata_NPS_cal_vtpClusY);
   fChain->SetBranchAddress("NPS.cal.vtpClusY", NPS_cal_vtpClusY, &b_NPS_cal_vtpClusY);
   fChain->SetBranchAddress("Ndata.T.hms.hEDTM_vecTdcTime", &Ndata_T_hms_hEDTM_vecTdcTime, &b_Ndata_T_hms_hEDTM_vecTdcTime);
   fChain->SetBranchAddress("T.hms.hEDTM_vecTdcTime", T_hms_hEDTM_vecTdcTime, &b_T_hms_hEDTM_vecTdcTime);
   fChain->SetBranchAddress("Ndata.T.hms.hEDTM_vecTdcTimeRaw", &Ndata_T_hms_hEDTM_vecTdcTimeRaw, &b_Ndata_T_hms_hEDTM_vecTdcTimeRaw);
   fChain->SetBranchAddress("T.hms.hEDTM_vecTdcTimeRaw", T_hms_hEDTM_vecTdcTimeRaw, &b_T_hms_hEDTM_vecTdcTimeRaw);
   fChain->SetBranchAddress("Ndata.T.hms.hTRIG3_vecTdcTime", &Ndata_T_hms_hTRIG3_vecTdcTime, &b_Ndata_T_hms_hTRIG3_vecTdcTime);
   fChain->SetBranchAddress("T.hms.hTRIG3_vecTdcTime", T_hms_hTRIG3_vecTdcTime, &b_T_hms_hTRIG3_vecTdcTime);
   fChain->SetBranchAddress("Ndata.T.hms.hTRIG3_vecTdcTimeRaw", &Ndata_T_hms_hTRIG3_vecTdcTimeRaw, &b_Ndata_T_hms_hTRIG3_vecTdcTimeRaw);
   fChain->SetBranchAddress("T.hms.hTRIG3_vecTdcTimeRaw", T_hms_hTRIG3_vecTdcTimeRaw, &b_T_hms_hTRIG3_vecTdcTimeRaw);
   fChain->SetBranchAddress("Ndata.T.hms.hTRIG6_vecTdcTime", &Ndata_T_hms_hTRIG6_vecTdcTime, &b_Ndata_T_hms_hTRIG6_vecTdcTime);
   fChain->SetBranchAddress("T.hms.hTRIG6_vecTdcTime", T_hms_hTRIG6_vecTdcTime, &b_T_hms_hTRIG6_vecTdcTime);
   fChain->SetBranchAddress("Ndata.T.hms.hTRIG6_vecTdcTimeRaw", &Ndata_T_hms_hTRIG6_vecTdcTimeRaw, &b_Ndata_T_hms_hTRIG6_vecTdcTimeRaw);
   fChain->SetBranchAddress("T.hms.hTRIG6_vecTdcTimeRaw", T_hms_hTRIG6_vecTdcTimeRaw, &b_T_hms_hTRIG6_vecTdcTimeRaw);
   fChain->SetBranchAddress("CTime.epCoinTime1_ROC1", &CTime_epCoinTime1_ROC1, &b_CTime_epCoinTime1_ROC1);
   fChain->SetBranchAddress("CTime.epCoinTime2_ROC1", &CTime_epCoinTime2_ROC1, &b_CTime_epCoinTime2_ROC1);
   fChain->SetBranchAddress("H.cal.eprtracknorm", &H_cal_eprtracknorm, &b_H_cal_eprtracknorm);
   fChain->SetBranchAddress("H.cal.etotnorm", &H_cal_etotnorm, &b_H_cal_etotnorm);
   fChain->SetBranchAddress("H.cal.etottracknorm", &H_cal_etottracknorm, &b_H_cal_etottracknorm);
   fChain->SetBranchAddress("H.cal.etracknorm", &H_cal_etracknorm, &b_H_cal_etracknorm);
   fChain->SetBranchAddress("H.cer.npeSum", &H_cer_npeSum, &b_H_cer_npeSum);
   fChain->SetBranchAddress("H.dc.1u1.RefTime", &H_dc_1u1_RefTime, &b_H_dc_1u1_RefTime);
   fChain->SetBranchAddress("H.dc.1u1.nhit", &H_dc_1u1_nhit, &b_H_dc_1u1_nhit);
   fChain->SetBranchAddress("H.dc.1u2.RefTime", &H_dc_1u2_RefTime, &b_H_dc_1u2_RefTime);
   fChain->SetBranchAddress("H.dc.1u2.nhit", &H_dc_1u2_nhit, &b_H_dc_1u2_nhit);
   fChain->SetBranchAddress("H.dc.1v1.RefTime", &H_dc_1v1_RefTime, &b_H_dc_1v1_RefTime);
   fChain->SetBranchAddress("H.dc.1v1.nhit", &H_dc_1v1_nhit, &b_H_dc_1v1_nhit);
   fChain->SetBranchAddress("H.dc.1v2.RefTime", &H_dc_1v2_RefTime, &b_H_dc_1v2_RefTime);
   fChain->SetBranchAddress("H.dc.1v2.nhit", &H_dc_1v2_nhit, &b_H_dc_1v2_nhit);
   fChain->SetBranchAddress("H.dc.1x1.RefTime", &H_dc_1x1_RefTime, &b_H_dc_1x1_RefTime);
   fChain->SetBranchAddress("H.dc.1x1.nhit", &H_dc_1x1_nhit, &b_H_dc_1x1_nhit);
   fChain->SetBranchAddress("H.dc.1x2.RefTime", &H_dc_1x2_RefTime, &b_H_dc_1x2_RefTime);
   fChain->SetBranchAddress("H.dc.1x2.nhit", &H_dc_1x2_nhit, &b_H_dc_1x2_nhit);
   fChain->SetBranchAddress("H.dc.2u1.RefTime", &H_dc_2u1_RefTime, &b_H_dc_2u1_RefTime);
   fChain->SetBranchAddress("H.dc.2u1.nhit", &H_dc_2u1_nhit, &b_H_dc_2u1_nhit);
   fChain->SetBranchAddress("H.dc.2u2.RefTime", &H_dc_2u2_RefTime, &b_H_dc_2u2_RefTime);
   fChain->SetBranchAddress("H.dc.2u2.nhit", &H_dc_2u2_nhit, &b_H_dc_2u2_nhit);
   fChain->SetBranchAddress("H.dc.2v1.RefTime", &H_dc_2v1_RefTime, &b_H_dc_2v1_RefTime);
   fChain->SetBranchAddress("H.dc.2v1.nhit", &H_dc_2v1_nhit, &b_H_dc_2v1_nhit);
   fChain->SetBranchAddress("H.dc.2v2.RefTime", &H_dc_2v2_RefTime, &b_H_dc_2v2_RefTime);
   fChain->SetBranchAddress("H.dc.2v2.nhit", &H_dc_2v2_nhit, &b_H_dc_2v2_nhit);
   fChain->SetBranchAddress("H.dc.2x1.RefTime", &H_dc_2x1_RefTime, &b_H_dc_2x1_RefTime);
   fChain->SetBranchAddress("H.dc.2x1.nhit", &H_dc_2x1_nhit, &b_H_dc_2x1_nhit);
   fChain->SetBranchAddress("H.dc.2x2.RefTime", &H_dc_2x2_RefTime, &b_H_dc_2x2_RefTime);
   fChain->SetBranchAddress("H.dc.2x2.nhit", &H_dc_2x2_nhit, &b_H_dc_2x2_nhit);
   fChain->SetBranchAddress("H.dc.Ch1.maxhits", &H_dc_Ch1_maxhits, &b_H_dc_Ch1_maxhits);
   fChain->SetBranchAddress("H.dc.Ch1.nhit", &H_dc_Ch1_nhit, &b_H_dc_Ch1_nhit);
   fChain->SetBranchAddress("H.dc.Ch1.spacepoints", &H_dc_Ch1_spacepoints, &b_H_dc_Ch1_spacepoints);
   fChain->SetBranchAddress("H.dc.Ch1.trawhit", &H_dc_Ch1_trawhit, &b_H_dc_Ch1_trawhit);
   fChain->SetBranchAddress("H.dc.Ch2.maxhits", &H_dc_Ch2_maxhits, &b_H_dc_Ch2_maxhits);
   fChain->SetBranchAddress("H.dc.Ch2.nhit", &H_dc_Ch2_nhit, &b_H_dc_Ch2_nhit);
   fChain->SetBranchAddress("H.dc.Ch2.spacepoints", &H_dc_Ch2_spacepoints, &b_H_dc_Ch2_spacepoints);
   fChain->SetBranchAddress("H.dc.Ch2.trawhit", &H_dc_Ch2_trawhit, &b_H_dc_Ch2_trawhit);
   fChain->SetBranchAddress("H.dc.InsideDipoleExit", &H_dc_InsideDipoleExit, &b_H_dc_InsideDipoleExit);
   fChain->SetBranchAddress("H.dc.chisq", &H_dc_chisq, &b_H_dc_chisq);
   fChain->SetBranchAddress("H.dc.gtrack_nsp", &H_dc_gtrack_nsp, &b_H_dc_gtrack_nsp);
   fChain->SetBranchAddress("H.dc.nhit", &H_dc_nhit, &b_H_dc_nhit);
   fChain->SetBranchAddress("H.dc.nsp", &H_dc_nsp, &b_H_dc_nsp);
   fChain->SetBranchAddress("H.dc.ntrack", &H_dc_ntrack, &b_H_dc_ntrack);
   fChain->SetBranchAddress("H.dc.sp1_id", &H_dc_sp1_id, &b_H_dc_sp1_id);
   fChain->SetBranchAddress("H.dc.sp2_id", &H_dc_sp2_id, &b_H_dc_sp2_id);
   fChain->SetBranchAddress("H.dc.stubtest", &H_dc_stubtest, &b_H_dc_stubtest);
   fChain->SetBranchAddress("H.dc.tnhit", &H_dc_tnhit, &b_H_dc_tnhit);
   fChain->SetBranchAddress("H.dc.trawhit", &H_dc_trawhit, &b_H_dc_trawhit);
   fChain->SetBranchAddress("H.dc.x_fp", &H_dc_x_fp, &b_H_dc_x_fp);
   fChain->SetBranchAddress("H.dc.xp_fp", &H_dc_xp_fp, &b_H_dc_xp_fp);
   fChain->SetBranchAddress("H.dc.y_fp", &H_dc_y_fp, &b_H_dc_y_fp);
   fChain->SetBranchAddress("H.dc.yp_fp", &H_dc_yp_fp, &b_H_dc_yp_fp);
   fChain->SetBranchAddress("H.extcor.delta_dp", &H_extcor_delta_dp, &b_H_extcor_delta_dp);
   fChain->SetBranchAddress("H.extcor.delta_p", &H_extcor_delta_p, &b_H_extcor_delta_p);
   fChain->SetBranchAddress("H.extcor.delta_xptar", &H_extcor_delta_xptar, &b_H_extcor_delta_xptar);
   fChain->SetBranchAddress("H.extcor.dp", &H_extcor_dp, &b_H_extcor_dp);
   fChain->SetBranchAddress("H.extcor.ok", &H_extcor_ok, &b_H_extcor_ok);
   fChain->SetBranchAddress("H.extcor.p", &H_extcor_p, &b_H_extcor_p);
   fChain->SetBranchAddress("H.extcor.ph", &H_extcor_ph, &b_H_extcor_ph);
   fChain->SetBranchAddress("H.extcor.px", &H_extcor_px, &b_H_extcor_px);
   fChain->SetBranchAddress("H.extcor.py", &H_extcor_py, &b_H_extcor_py);
   fChain->SetBranchAddress("H.extcor.pz", &H_extcor_pz, &b_H_extcor_pz);
   fChain->SetBranchAddress("H.extcor.th", &H_extcor_th, &b_H_extcor_th);
   fChain->SetBranchAddress("H.extcor.x", &H_extcor_x, &b_H_extcor_x);
   fChain->SetBranchAddress("H.extcor.xsieve", &H_extcor_xsieve, &b_H_extcor_xsieve);
   fChain->SetBranchAddress("H.extcor.y", &H_extcor_y, &b_H_extcor_y);
   fChain->SetBranchAddress("H.extcor.ysieve", &H_extcor_ysieve, &b_H_extcor_ysieve);
   fChain->SetBranchAddress("H.gtr.beta", &H_gtr_beta, &b_H_gtr_beta);
   fChain->SetBranchAddress("H.gtr.dp", &H_gtr_dp, &b_H_gtr_dp);
   fChain->SetBranchAddress("H.gtr.index", &H_gtr_index, &b_H_gtr_index);
   fChain->SetBranchAddress("H.gtr.ok", &H_gtr_ok, &b_H_gtr_ok);
   fChain->SetBranchAddress("H.gtr.p", &H_gtr_p, &b_H_gtr_p);
   fChain->SetBranchAddress("H.gtr.ph", &H_gtr_ph, &b_H_gtr_ph);
   fChain->SetBranchAddress("H.gtr.px", &H_gtr_px, &b_H_gtr_px);
   fChain->SetBranchAddress("H.gtr.py", &H_gtr_py, &b_H_gtr_py);
   fChain->SetBranchAddress("H.gtr.pz", &H_gtr_pz, &b_H_gtr_pz);
   fChain->SetBranchAddress("H.gtr.th", &H_gtr_th, &b_H_gtr_th);
   fChain->SetBranchAddress("H.gtr.x", &H_gtr_x, &b_H_gtr_x);
   fChain->SetBranchAddress("H.gtr.y", &H_gtr_y, &b_H_gtr_y);
   fChain->SetBranchAddress("H.hod.betanotrack", &H_hod_betanotrack, &b_H_hod_betanotrack);
   fChain->SetBranchAddress("H.hod.fpHitsTime", &H_hod_fpHitsTime, &b_H_hod_fpHitsTime);
   fChain->SetBranchAddress("H.hod.goodscinhit", &H_hod_goodscinhit, &b_H_hod_goodscinhit);
   fChain->SetBranchAddress("H.hod.starttime", &H_hod_starttime, &b_H_hod_starttime);
   fChain->SetBranchAddress("H.kin.Q2", &H_kin_Q2, &b_H_kin_Q2);
   fChain->SetBranchAddress("H.kin.W", &H_kin_W, &b_H_kin_W);
   fChain->SetBranchAddress("H.kin.W2", &H_kin_W2, &b_H_kin_W2);
   fChain->SetBranchAddress("H.kin.epsilon", &H_kin_epsilon, &b_H_kin_epsilon);
   fChain->SetBranchAddress("H.kin.nu", &H_kin_nu, &b_H_kin_nu);
   fChain->SetBranchAddress("H.kin.omega", &H_kin_omega, &b_H_kin_omega);
   fChain->SetBranchAddress("H.kin.ph_q", &H_kin_ph_q, &b_H_kin_ph_q);
   fChain->SetBranchAddress("H.kin.q3m", &H_kin_q3m, &b_H_kin_q3m);
   fChain->SetBranchAddress("H.kin.q_x", &H_kin_q_x, &b_H_kin_q_x);
   fChain->SetBranchAddress("H.kin.q_y", &H_kin_q_y, &b_H_kin_q_y);
   fChain->SetBranchAddress("H.kin.q_z", &H_kin_q_z, &b_H_kin_q_z);
   fChain->SetBranchAddress("H.kin.scat_ang_deg", &H_kin_scat_ang_deg, &b_H_kin_scat_ang_deg);
   fChain->SetBranchAddress("H.kin.scat_ang_rad", &H_kin_scat_ang_rad, &b_H_kin_scat_ang_rad);
   fChain->SetBranchAddress("H.kin.th_q", &H_kin_th_q, &b_H_kin_th_q);
   fChain->SetBranchAddress("H.kin.x_bj", &H_kin_x_bj, &b_H_kin_x_bj);
   fChain->SetBranchAddress("H.react.ok", &H_react_ok, &b_H_react_ok);
   fChain->SetBranchAddress("H.react.x", &H_react_x, &b_H_react_x);
   fChain->SetBranchAddress("H.react.y", &H_react_y, &b_H_react_y);
   fChain->SetBranchAddress("H.react.z", &H_react_z, &b_H_react_z);
   fChain->SetBranchAddress("NPS.cal.etot", &NPS_cal_etot, &b_NPS_cal_etot);
   fChain->SetBranchAddress("NPS.cal.fly.earray", &NPS_cal_fly_earray, &b_NPS_cal_fly_earray);
   fChain->SetBranchAddress("NPS.cal.fly.nclust", &NPS_cal_fly_nclust, &b_NPS_cal_fly_nclust);
   fChain->SetBranchAddress("NPS.cal.fly.ntracks", &NPS_cal_fly_ntracks, &b_NPS_cal_fly_ntracks);
   fChain->SetBranchAddress("NPS.cal.nclust", &NPS_cal_nclust, &b_NPS_cal_nclust);
   fChain->SetBranchAddress("NPS.cal.nhits", &NPS_cal_nhits, &b_NPS_cal_nhits);
   fChain->SetBranchAddress("NPS.kin.secondary.Erecoil", &NPS_kin_secondary_Erecoil, &b_NPS_kin_secondary_Erecoil);
   fChain->SetBranchAddress("NPS.kin.secondary.MandelS", &NPS_kin_secondary_MandelS, &b_NPS_kin_secondary_MandelS);
   fChain->SetBranchAddress("NPS.kin.secondary.MandelT", &NPS_kin_secondary_MandelT, &b_NPS_kin_secondary_MandelT);
   fChain->SetBranchAddress("NPS.kin.secondary.MandelU", &NPS_kin_secondary_MandelU, &b_NPS_kin_secondary_MandelU);
   fChain->SetBranchAddress("NPS.kin.secondary.Mrecoil", &NPS_kin_secondary_Mrecoil, &b_NPS_kin_secondary_Mrecoil);
   fChain->SetBranchAddress("NPS.kin.secondary.Prec_x", &NPS_kin_secondary_Prec_x, &b_NPS_kin_secondary_Prec_x);
   fChain->SetBranchAddress("NPS.kin.secondary.Prec_y", &NPS_kin_secondary_Prec_y, &b_NPS_kin_secondary_Prec_y);
   fChain->SetBranchAddress("NPS.kin.secondary.Prec_z", &NPS_kin_secondary_Prec_z, &b_NPS_kin_secondary_Prec_z);
   fChain->SetBranchAddress("NPS.kin.secondary.emiss", &NPS_kin_secondary_emiss, &b_NPS_kin_secondary_emiss);
   fChain->SetBranchAddress("NPS.kin.secondary.emiss_nuc", &NPS_kin_secondary_emiss_nuc, &b_NPS_kin_secondary_emiss_nuc);
   fChain->SetBranchAddress("NPS.kin.secondary.ph_bq", &NPS_kin_secondary_ph_bq, &b_NPS_kin_secondary_ph_bq);
   fChain->SetBranchAddress("NPS.kin.secondary.ph_xq", &NPS_kin_secondary_ph_xq, &b_NPS_kin_secondary_ph_xq);
   fChain->SetBranchAddress("NPS.kin.secondary.phb_cm", &NPS_kin_secondary_phb_cm, &b_NPS_kin_secondary_phb_cm);
   fChain->SetBranchAddress("NPS.kin.secondary.phx_cm", &NPS_kin_secondary_phx_cm, &b_NPS_kin_secondary_phx_cm);
   fChain->SetBranchAddress("NPS.kin.secondary.pmiss", &NPS_kin_secondary_pmiss, &b_NPS_kin_secondary_pmiss);
   fChain->SetBranchAddress("NPS.kin.secondary.pmiss_x", &NPS_kin_secondary_pmiss_x, &b_NPS_kin_secondary_pmiss_x);
   fChain->SetBranchAddress("NPS.kin.secondary.pmiss_y", &NPS_kin_secondary_pmiss_y, &b_NPS_kin_secondary_pmiss_y);
   fChain->SetBranchAddress("NPS.kin.secondary.pmiss_z", &NPS_kin_secondary_pmiss_z, &b_NPS_kin_secondary_pmiss_z);
   fChain->SetBranchAddress("NPS.kin.secondary.px_cm", &NPS_kin_secondary_px_cm, &b_NPS_kin_secondary_px_cm);
   fChain->SetBranchAddress("NPS.kin.secondary.t_tot_cm", &NPS_kin_secondary_t_tot_cm, &b_NPS_kin_secondary_t_tot_cm);
   fChain->SetBranchAddress("NPS.kin.secondary.tb", &NPS_kin_secondary_tb, &b_NPS_kin_secondary_tb);
   fChain->SetBranchAddress("NPS.kin.secondary.tb_cm", &NPS_kin_secondary_tb_cm, &b_NPS_kin_secondary_tb_cm);
   fChain->SetBranchAddress("NPS.kin.secondary.th_bq", &NPS_kin_secondary_th_bq, &b_NPS_kin_secondary_th_bq);
   fChain->SetBranchAddress("NPS.kin.secondary.th_xq", &NPS_kin_secondary_th_xq, &b_NPS_kin_secondary_th_xq);
   fChain->SetBranchAddress("NPS.kin.secondary.thb_cm", &NPS_kin_secondary_thb_cm, &b_NPS_kin_secondary_thb_cm);
   fChain->SetBranchAddress("NPS.kin.secondary.thx_cm", &NPS_kin_secondary_thx_cm, &b_NPS_kin_secondary_thx_cm);
   fChain->SetBranchAddress("NPS.kin.secondary.tx", &NPS_kin_secondary_tx, &b_NPS_kin_secondary_tx);
   fChain->SetBranchAddress("NPS.kin.secondary.tx_cm", &NPS_kin_secondary_tx_cm, &b_NPS_kin_secondary_tx_cm);
   fChain->SetBranchAddress("NPS.kin.secondary.xangle", &NPS_kin_secondary_xangle, &b_NPS_kin_secondary_xangle);
   fChain->SetBranchAddress("T.helicity.cycle", &T_helicity_cycle, &b_T_helicity_cycle);
   fChain->SetBranchAddress("T.helicity.hel", &T_helicity_hel, &b_T_helicity_hel);
   fChain->SetBranchAddress("T.helicity.helicity", &T_helicity_helicity, &b_T_helicity_helicity);
   fChain->SetBranchAddress("T.helicity.helpred", &T_helicity_helpred, &b_T_helicity_helpred);
   fChain->SetBranchAddress("T.helicity.helrep", &T_helicity_helrep, &b_T_helicity_helrep);
   fChain->SetBranchAddress("T.helicity.mps", &T_helicity_mps, &b_T_helicity_mps);
   fChain->SetBranchAddress("T.helicity.nqrt", &T_helicity_nqrt, &b_T_helicity_nqrt);
   fChain->SetBranchAddress("T.helicity.pcheck", &T_helicity_pcheck, &b_T_helicity_pcheck);
   fChain->SetBranchAddress("T.helicity.qrt", &T_helicity_qrt, &b_T_helicity_qrt);
   fChain->SetBranchAddress("T.hms.hEDTM_tdcMultiplicity", &T_hms_hEDTM_tdcMultiplicity, &b_T_hms_hEDTM_tdcMultiplicity);
   fChain->SetBranchAddress("T.hms.hEDTM_tdcTime", &T_hms_hEDTM_tdcTime, &b_T_hms_hEDTM_tdcTime);
   fChain->SetBranchAddress("T.hms.hEDTM_tdcTimeRaw", &T_hms_hEDTM_tdcTimeRaw, &b_T_hms_hEDTM_tdcTimeRaw);
   fChain->SetBranchAddress("T.hms.hTRIG3_tdcMultiplicity", &T_hms_hTRIG3_tdcMultiplicity, &b_T_hms_hTRIG3_tdcMultiplicity);
   fChain->SetBranchAddress("T.hms.hTRIG3_tdcTime", &T_hms_hTRIG3_tdcTime, &b_T_hms_hTRIG3_tdcTime);
   fChain->SetBranchAddress("T.hms.hTRIG3_tdcTimeRaw", &T_hms_hTRIG3_tdcTimeRaw, &b_T_hms_hTRIG3_tdcTimeRaw);
   fChain->SetBranchAddress("T.hms.hTRIG6_tdcMultiplicity", &T_hms_hTRIG6_tdcMultiplicity, &b_T_hms_hTRIG6_tdcMultiplicity);
   fChain->SetBranchAddress("T.hms.hTRIG6_tdcTime", &T_hms_hTRIG6_tdcTime, &b_T_hms_hTRIG6_tdcTime);
   fChain->SetBranchAddress("T.hms.hTRIG6_tdcTimeRaw", &T_hms_hTRIG6_tdcTimeRaw, &b_T_hms_hTRIG6_tdcTimeRaw);
   fChain->SetBranchAddress("T.hms.npsTRIG1_tdcTimeRaw", &T_hms_npsTRIG1_tdcTimeRaw, &b_T_hms_npsTRIG1_tdcTimeRaw);
   fChain->SetBranchAddress("T.hms.npsTRIG6_tdcTimeRaw", &T_hms_npsTRIG6_tdcTimeRaw, &b_T_hms_npsTRIG6_tdcTimeRaw);
   fChain->SetBranchAddress("H.rb.raster.frxaRawAdc", &H_rb_raster_frxaRawAdc, &b_H_rb_raster_frxaRawAdc);
   fChain->SetBranchAddress("H.rb.raster.frxbRawAdc", &H_rb_raster_frxbRawAdc, &b_H_rb_raster_frxbRawAdc);
   fChain->SetBranchAddress("H.rb.raster.fryaRawAdc", &H_rb_raster_fryaRawAdc, &b_H_rb_raster_fryaRawAdc);
   fChain->SetBranchAddress("H.rb.raster.frybRawAdc", &H_rb_raster_frybRawAdc, &b_H_rb_raster_frybRawAdc);
   fChain->SetBranchAddress("IBC3H00CRCUR4", &IBC3H00CRCUR4, &b_IBC3H00CRCUR4);
   fChain->SetBranchAddress("hac_bcm_average", &hac_bcm_average, &b_hac_bcm_average);
   fChain->SetBranchAddress("ibcm1", &ibcm1, &b_ibcm1);
   fChain->SetBranchAddress("ibcm2", &ibcm2, &b_ibcm2);
   fChain->SetBranchAddress("iunser", &iunser, &b_iunser);
   fChain->SetBranchAddress("itov3out", &itov3out, &b_itov3out);
   fChain->SetBranchAddress("itov4out", &itov4out, &b_itov4out);
   fChain->SetBranchAddress("ecHMS_Angle", &ecHMS_Angle, &b_ecHMS_Angle);
   fChain->SetBranchAddress("ecP_HMS", &ecP_HMS, &b_ecP_HMS);
   fChain->SetBranchAddress("ecQ1_Set_Current", &ecQ1_Set_Current, &b_ecQ1_Set_Current);
   fChain->SetBranchAddress("ecQ2_I_True", &ecQ2_I_True, &b_ecQ2_I_True);
   fChain->SetBranchAddress("ecQ2_Set_Current", &ecQ2_Set_Current, &b_ecQ2_Set_Current);
//    fChain->SetBranchAddress("ecQ2_I_True", &ecQ2_I_True, &b_ecQ2_I_True);
   fChain->SetBranchAddress("ecQ3_Set_Current", &ecQ3_Set_Current, &b_ecQ3_Set_Current);
   fChain->SetBranchAddress("ecQ3_I_True", &ecQ3_I_True, &b_ecQ3_I_True);
   fChain->SetBranchAddress("ecDI_B_Set_NMR", &ecDI_B_Set_NMR, &b_ecDI_B_Set_NMR);
   fChain->SetBranchAddress("ecDI_B_True_NMR", &ecDI_B_True_NMR, &b_ecDI_B_True_NMR);
   fChain->SetBranchAddress("IPM3H07A.XRAW", &IPM3H07A_XRAW, &b_IPM3H07A_XRAW);
   fChain->SetBranchAddress("IPM3H07A.YRAW", &IPM3H07A_YRAW, &b_IPM3H07A_YRAW);
   fChain->SetBranchAddress("IPM3H07B.XRAW", &IPM3H07B_XRAW, &b_IPM3H07B_XRAW);
   fChain->SetBranchAddress("IPM3H07B.YRAW", &IPM3H07B_YRAW, &b_IPM3H07B_YRAW);
   fChain->SetBranchAddress("IPM3H07C.XRAW", &IPM3H07C_XRAW, &b_IPM3H07C_XRAW);
   fChain->SetBranchAddress("IPM3H07C.YRAW", &IPM3H07C_YRAW, &b_IPM3H07C_YRAW);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_1", &hcnps_intlk_cz_t_back_1, &b_hcnps_intlk_cz_t_back_1);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_2", &hcnps_intlk_cz_t_back_2, &b_hcnps_intlk_cz_t_back_2);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_3", &hcnps_intlk_cz_t_back_3, &b_hcnps_intlk_cz_t_back_3);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_4", &hcnps_intlk_cz_t_back_4, &b_hcnps_intlk_cz_t_back_4);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_5", &hcnps_intlk_cz_t_back_5, &b_hcnps_intlk_cz_t_back_5);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_6", &hcnps_intlk_cz_t_back_6, &b_hcnps_intlk_cz_t_back_6);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_7", &hcnps_intlk_cz_t_back_7, &b_hcnps_intlk_cz_t_back_7);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_8", &hcnps_intlk_cz_t_back_8, &b_hcnps_intlk_cz_t_back_8);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_9", &hcnps_intlk_cz_t_back_9, &b_hcnps_intlk_cz_t_back_9);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_10", &hcnps_intlk_cz_t_back_10, &b_hcnps_intlk_cz_t_back_10);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_11", &hcnps_intlk_cz_t_back_11, &b_hcnps_intlk_cz_t_back_11);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_12", &hcnps_intlk_cz_t_back_12, &b_hcnps_intlk_cz_t_back_12);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_13", &hcnps_intlk_cz_t_back_13, &b_hcnps_intlk_cz_t_back_13);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_14", &hcnps_intlk_cz_t_back_14, &b_hcnps_intlk_cz_t_back_14);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_15", &hcnps_intlk_cz_t_back_15, &b_hcnps_intlk_cz_t_back_15);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_16", &hcnps_intlk_cz_t_back_16, &b_hcnps_intlk_cz_t_back_16);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_17", &hcnps_intlk_cz_t_back_17, &b_hcnps_intlk_cz_t_back_17);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_18", &hcnps_intlk_cz_t_back_18, &b_hcnps_intlk_cz_t_back_18);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_19", &hcnps_intlk_cz_t_back_19, &b_hcnps_intlk_cz_t_back_19);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_20", &hcnps_intlk_cz_t_back_20, &b_hcnps_intlk_cz_t_back_20);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_21", &hcnps_intlk_cz_t_back_21, &b_hcnps_intlk_cz_t_back_21);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_22", &hcnps_intlk_cz_t_back_22, &b_hcnps_intlk_cz_t_back_22);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_23", &hcnps_intlk_cz_t_back_23, &b_hcnps_intlk_cz_t_back_23);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_24", &hcnps_intlk_cz_t_back_24, &b_hcnps_intlk_cz_t_back_24);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_25", &hcnps_intlk_cz_t_back_25, &b_hcnps_intlk_cz_t_back_25);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_26", &hcnps_intlk_cz_t_back_26, &b_hcnps_intlk_cz_t_back_26);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_27", &hcnps_intlk_cz_t_back_27, &b_hcnps_intlk_cz_t_back_27);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_28", &hcnps_intlk_cz_t_back_28, &b_hcnps_intlk_cz_t_back_28);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_29", &hcnps_intlk_cz_t_back_29, &b_hcnps_intlk_cz_t_back_29);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_30", &hcnps_intlk_cz_t_back_30, &b_hcnps_intlk_cz_t_back_30);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_31", &hcnps_intlk_cz_t_back_31, &b_hcnps_intlk_cz_t_back_31);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_32", &hcnps_intlk_cz_t_back_32, &b_hcnps_intlk_cz_t_back_32);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_33", &hcnps_intlk_cz_t_back_33, &b_hcnps_intlk_cz_t_back_33);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_34", &hcnps_intlk_cz_t_back_34, &b_hcnps_intlk_cz_t_back_34);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_35", &hcnps_intlk_cz_t_back_35, &b_hcnps_intlk_cz_t_back_35);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_36", &hcnps_intlk_cz_t_back_36, &b_hcnps_intlk_cz_t_back_36);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_37", &hcnps_intlk_cz_t_back_37, &b_hcnps_intlk_cz_t_back_37);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_38", &hcnps_intlk_cz_t_back_38, &b_hcnps_intlk_cz_t_back_38);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_39", &hcnps_intlk_cz_t_back_39, &b_hcnps_intlk_cz_t_back_39);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_40", &hcnps_intlk_cz_t_back_40, &b_hcnps_intlk_cz_t_back_40);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_41", &hcnps_intlk_cz_t_back_41, &b_hcnps_intlk_cz_t_back_41);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_42", &hcnps_intlk_cz_t_back_42, &b_hcnps_intlk_cz_t_back_42);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_43", &hcnps_intlk_cz_t_back_43, &b_hcnps_intlk_cz_t_back_43);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_44", &hcnps_intlk_cz_t_back_44, &b_hcnps_intlk_cz_t_back_44);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_45", &hcnps_intlk_cz_t_back_45, &b_hcnps_intlk_cz_t_back_45);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_46", &hcnps_intlk_cz_t_back_46, &b_hcnps_intlk_cz_t_back_46);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_47", &hcnps_intlk_cz_t_back_47, &b_hcnps_intlk_cz_t_back_47);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_48", &hcnps_intlk_cz_t_back_48, &b_hcnps_intlk_cz_t_back_48);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_49", &hcnps_intlk_cz_t_back_49, &b_hcnps_intlk_cz_t_back_49);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_50", &hcnps_intlk_cz_t_back_50, &b_hcnps_intlk_cz_t_back_50);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_51", &hcnps_intlk_cz_t_back_51, &b_hcnps_intlk_cz_t_back_51);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_52", &hcnps_intlk_cz_t_back_52, &b_hcnps_intlk_cz_t_back_52);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_53", &hcnps_intlk_cz_t_back_53, &b_hcnps_intlk_cz_t_back_53);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_54", &hcnps_intlk_cz_t_back_54, &b_hcnps_intlk_cz_t_back_54);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_55", &hcnps_intlk_cz_t_back_55, &b_hcnps_intlk_cz_t_back_55);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_back_56", &hcnps_intlk_cz_t_back_56, &b_hcnps_intlk_cz_t_back_56);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_1", &hcnps_intlk_cz_t_front_1, &b_hcnps_intlk_cz_t_front_1);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_2", &hcnps_intlk_cz_t_front_2, &b_hcnps_intlk_cz_t_front_2);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_3", &hcnps_intlk_cz_t_front_3, &b_hcnps_intlk_cz_t_front_3);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_4", &hcnps_intlk_cz_t_front_4, &b_hcnps_intlk_cz_t_front_4);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_5", &hcnps_intlk_cz_t_front_5, &b_hcnps_intlk_cz_t_front_5);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_6", &hcnps_intlk_cz_t_front_6, &b_hcnps_intlk_cz_t_front_6);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_7", &hcnps_intlk_cz_t_front_7, &b_hcnps_intlk_cz_t_front_7);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_8", &hcnps_intlk_cz_t_front_8, &b_hcnps_intlk_cz_t_front_8);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_9", &hcnps_intlk_cz_t_front_9, &b_hcnps_intlk_cz_t_front_9);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_10", &hcnps_intlk_cz_t_front_10, &b_hcnps_intlk_cz_t_front_10);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_11", &hcnps_intlk_cz_t_front_11, &b_hcnps_intlk_cz_t_front_11);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_12", &hcnps_intlk_cz_t_front_12, &b_hcnps_intlk_cz_t_front_12);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_13", &hcnps_intlk_cz_t_front_13, &b_hcnps_intlk_cz_t_front_13);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_14", &hcnps_intlk_cz_t_front_14, &b_hcnps_intlk_cz_t_front_14);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_15", &hcnps_intlk_cz_t_front_15, &b_hcnps_intlk_cz_t_front_15);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_16", &hcnps_intlk_cz_t_front_16, &b_hcnps_intlk_cz_t_front_16);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_17", &hcnps_intlk_cz_t_front_17, &b_hcnps_intlk_cz_t_front_17);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_18", &hcnps_intlk_cz_t_front_18, &b_hcnps_intlk_cz_t_front_18);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_19", &hcnps_intlk_cz_t_front_19, &b_hcnps_intlk_cz_t_front_19);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_20", &hcnps_intlk_cz_t_front_20, &b_hcnps_intlk_cz_t_front_20);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_21", &hcnps_intlk_cz_t_front_21, &b_hcnps_intlk_cz_t_front_21);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_22", &hcnps_intlk_cz_t_front_22, &b_hcnps_intlk_cz_t_front_22);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_23", &hcnps_intlk_cz_t_front_23, &b_hcnps_intlk_cz_t_front_23);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_24", &hcnps_intlk_cz_t_front_24, &b_hcnps_intlk_cz_t_front_24);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_25", &hcnps_intlk_cz_t_front_25, &b_hcnps_intlk_cz_t_front_25);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_26", &hcnps_intlk_cz_t_front_26, &b_hcnps_intlk_cz_t_front_26);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_27", &hcnps_intlk_cz_t_front_27, &b_hcnps_intlk_cz_t_front_27);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_28", &hcnps_intlk_cz_t_front_28, &b_hcnps_intlk_cz_t_front_28);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_29", &hcnps_intlk_cz_t_front_29, &b_hcnps_intlk_cz_t_front_29);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_30", &hcnps_intlk_cz_t_front_30, &b_hcnps_intlk_cz_t_front_30);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_31", &hcnps_intlk_cz_t_front_31, &b_hcnps_intlk_cz_t_front_31);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_32", &hcnps_intlk_cz_t_front_32, &b_hcnps_intlk_cz_t_front_32);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_33", &hcnps_intlk_cz_t_front_33, &b_hcnps_intlk_cz_t_front_33);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_34", &hcnps_intlk_cz_t_front_34, &b_hcnps_intlk_cz_t_front_34);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_35", &hcnps_intlk_cz_t_front_35, &b_hcnps_intlk_cz_t_front_35);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_36", &hcnps_intlk_cz_t_front_36, &b_hcnps_intlk_cz_t_front_36);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_37", &hcnps_intlk_cz_t_front_37, &b_hcnps_intlk_cz_t_front_37);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_38", &hcnps_intlk_cz_t_front_38, &b_hcnps_intlk_cz_t_front_38);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_39", &hcnps_intlk_cz_t_front_39, &b_hcnps_intlk_cz_t_front_39);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_40", &hcnps_intlk_cz_t_front_40, &b_hcnps_intlk_cz_t_front_40);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_41", &hcnps_intlk_cz_t_front_41, &b_hcnps_intlk_cz_t_front_41);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_42", &hcnps_intlk_cz_t_front_42, &b_hcnps_intlk_cz_t_front_42);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_43", &hcnps_intlk_cz_t_front_43, &b_hcnps_intlk_cz_t_front_43);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_44", &hcnps_intlk_cz_t_front_44, &b_hcnps_intlk_cz_t_front_44);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_45", &hcnps_intlk_cz_t_front_45, &b_hcnps_intlk_cz_t_front_45);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_46", &hcnps_intlk_cz_t_front_46, &b_hcnps_intlk_cz_t_front_46);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_47", &hcnps_intlk_cz_t_front_47, &b_hcnps_intlk_cz_t_front_47);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_48", &hcnps_intlk_cz_t_front_48, &b_hcnps_intlk_cz_t_front_48);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_49", &hcnps_intlk_cz_t_front_49, &b_hcnps_intlk_cz_t_front_49);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_50", &hcnps_intlk_cz_t_front_50, &b_hcnps_intlk_cz_t_front_50);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_51", &hcnps_intlk_cz_t_front_51, &b_hcnps_intlk_cz_t_front_51);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_52", &hcnps_intlk_cz_t_front_52, &b_hcnps_intlk_cz_t_front_52);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_53", &hcnps_intlk_cz_t_front_53, &b_hcnps_intlk_cz_t_front_53);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_54", &hcnps_intlk_cz_t_front_54, &b_hcnps_intlk_cz_t_front_54);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_55", &hcnps_intlk_cz_t_front_55, &b_hcnps_intlk_cz_t_front_55);
   fChain->SetBranchAddress("hcnps_intlk_cz_t_front_56", &hcnps_intlk_cz_t_front_56, &b_hcnps_intlk_cz_t_front_56);
   fChain->SetBranchAddress("hcnps_intlk_chiller_CZ_set_temp", &hcnps_intlk_chiller_CZ_set_temp, &b_hcnps_intlk_chiller_CZ_set_temp);
   fChain->SetBranchAddress("hcnps_intlk_chiller_EZ_set_temp", &hcnps_intlk_chiller_EZ_set_temp, &b_hcnps_intlk_chiller_EZ_set_temp);
   fChain->SetBranchAddress("hcnps_intlk_chiller_CZ_read_chiller_temp", &hcnps_intlk_chiller_CZ_read_chiller_temp, &b_hcnps_intlk_chiller_CZ_read_chiller_temp);
   fChain->SetBranchAddress("hcnps_intlk_chiller_EZ_read_chiller_temp", &hcnps_intlk_chiller_EZ_read_chiller_temp, &b_hcnps_intlk_chiller_EZ_read_chiller_temp);
   fChain->SetBranchAddress("hcnps_intlk_chiller_CZ_read_set_temp", &hcnps_intlk_chiller_CZ_read_set_temp, &b_hcnps_intlk_chiller_CZ_read_set_temp);
   fChain->SetBranchAddress("hcnps_intlk_chiller_EZ_read_set_temp", &hcnps_intlk_chiller_EZ_read_set_temp, &b_hcnps_intlk_chiller_EZ_read_set_temp);
   fChain->SetBranchAddress("fEvtHdr.fEvtTime", &fEvtHdr_fEvtTime, &b_Event_Branch_fEvtHdr_fEvtTime);
   fChain->SetBranchAddress("fEvtHdr.fEvtNum", &fEvtHdr_fEvtNum, &b_Event_Branch_fEvtHdr_fEvtNum);
   fChain->SetBranchAddress("fEvtHdr.fEvtType", &fEvtHdr_fEvtType, &b_Event_Branch_fEvtHdr_fEvtType);
   fChain->SetBranchAddress("fEvtHdr.fEvtLen", &fEvtHdr_fEvtLen, &b_Event_Branch_fEvtHdr_fEvtLen);
   fChain->SetBranchAddress("fEvtHdr.fHelicity", &fEvtHdr_fHelicity, &b_Event_Branch_fEvtHdr_fHelicity);
   fChain->SetBranchAddress("fEvtHdr.fTrigBits", &fEvtHdr_fTrigBits, &b_Event_Branch_fEvtHdr_fTrigBits);
   fChain->SetBranchAddress("fEvtHdr.fRun", &fEvtHdr_fRun, &b_Event_Branch_fEvtHdr_fRun);
   Notify();
}

Bool_t online::Notify()
{
   // The Notify() function is called when a new file is opened. This
   // can be either for a new TTree in a TChain or when when a new TTree
   // is started when using PROOF. It is normally not necessary to make changes
   // to the generated code, but the routine can be extended by the
   // user if needed. The return value is currently not used.

   return kTRUE;
}

void online::Show(Long64_t entry)
{
// Print contents of entry.
// If entry is not specified, print current entry
   if (!fChain) return;
   fChain->Show(entry);
}
Int_t online::Cut(Long64_t entry)
{
// This function may be called from Loop.
// returns  1 if entry is accepted.
// returns -1 otherwise.
   return 1;
}
#endif // #ifdef online_cxx
