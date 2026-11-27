#pragma once
// Pure Zen v1.2.0 original 100-program expansion; include inside namespace purezen.
inline std::vector<FactoryPreset> makeFactoryV120() {
 std::vector<FactoryPreset> o; o.reserve(100);
 static const int waves[10][10]={{0,1,35,54,64,65,66,47,0,1},{3,51,52,53,58,42,59,3,52,58},{11,17,39,45,57,71,75,38,7,57},{28,60,69,70,31,63,28,60,70,69},{2,14,18,15,20,43,40,41,34,48},{71,72,73,76,77,78,79,80,81,57},{58,59,49,42,53,3,55,59,42,51},{51,52,53,74,51,52,53,58,52,51},{41,42,32,55,33,20,49,41,55,42},{64,65,66,54,35,64,54,66,35,54}};
 static const int cats[10]={1,2,3,4,8,10,12,13,14,18};
 static const char* cn[10]={"Keys","Pads","Leads","Basses","Plucks","Synths","Atmos","Choir","Bells","EPiano"};
 static const int vaW[8]={kSaw,kSquare,kTri,kSine,kRamp,kMovSaw,kSine2,kTri2};
 static const char* n[10][10]={
 {"Felt Lantern","Ivory Current","Afterglow Piano","Soft Frame","Blue Hour Keys","Glass Upright","Low Tide Piano","Velvet Hammers","Roomlight EP","Sunday Chords"},
 {"Cloud Atlas","Slow Bloom","Silver Orchard","Night Draper","Hollow Aurora","Warm Current","Wide Silence","Lunar Thread","Soft Focus","Drift Garden"},
 {"Copper Thread","Neon Reed","Bright Needle","Paper Signal","Glass Runner","Cinder Lead","Arc Light","High Window","Silver Kite","Quick Current"},
 {"Oak Foundation","Sub Lantern","Round Circuit","Deep Pocket","Iron Bloom","Soft Voltage","Low Orbit","Rubber Cable","Night Anchor","Wide Root"},
 {"Thumbprint","Cedar Drops","Glass Beads","Bright Pebble","Tiny Engine","Wooden Halo","Copper Marbles","Soft Mallet","Bell Seed","Pocket Sparks"},
 {"Violet Relay","Pulse Orchard","Motion Study","Square Weather","Ladder Bloom","Prism Sequence","Static Garden","Saw Compass","Orbit Machine","Signal Mosaic"},
 {"Farshore Mist","Weather Loom","Distant Window","Air Between","Blue Hush","Slow Distance","Quiet Meteor","Rain Archive","Soft Horizon","Cloud Memory"},
 {"Open Vowels","Murmur Light","Vesper Room","Amber Choir","Long Breath","Silk Chorus","Small Cathedral","Human Halo","Still Voices","Distant Amen"},
 {"Chime Lantern","Glass Orchard","Silver Mallet","Bell Weather","Tiny Constellation","Crystal Path","Hollow Bronze","Night Chimes","Bright Vessel","Slow Bell"},
 {"Tine Afterglow","Reed Velvet","Warm Suitcase","Electric Parlour","Soft Tremolo","Midnight Tine","Wide Electric","FM Candle","Dusty Electric","Golden Keys"}};
 const float a0[10]={2,80,4,3,1,8,180,220,3,4}, astep[10]={1,35,2,1,1,5,45,50,2,2};
 const float s0[10]={580,900,700,820,220,760,920,900,150,620},r0[10]={240,620,180,180,160,320,740,700,260,320},l0[10]={104,78,102,112,114,92,80,82,112,102};
 for(int f=0;f<10;++f) for(int i=0;i<10;++i){
  bool v=((i+f)%3)!=0; int wi=(i*3+f)%8; float cut=220.f+float((f*79+i*113)%760), atk=a0[f]+float(i%4)*astep[f];
  float dec=180.f+float((f*137+i*89)%480), sus=s0[f]+float((i%3)-1)*35.f, rel=r0[f]+float(i%4)*35.f, lev=l0[f]+float(i%3)*3.f;
  auto t=base(cats[f],-9.f,16.f+float((i*7+f*5)%36),(f==3||f==4)?2:1);
  if(v)t.p[0]=va(vaW[wi],cut,atk,dec,sus,rel,lev,(f==3&&i%3==0)?-12:((f==1||f==5||f==7)&&i%4==0?12:0));
  else t.p[0]=pcm(waves[f][i],atk,dec,sus,rel,lev,cut,(f==3&&i%3==0)?-12:0);
  t.p[0].amp_vs=35.f+float((i*13+f*9)%56); t.p[0].flt_vs=float((i*11+f*7)%48);
  if((i+f)%3!=1){if((i+f)%2==0)t.p[1]=va(vaW[(wi+3)%8],cut*(.72f+.04f*float(i%4)),atk*1.35f,dec*1.12f,sus*.86f,rel*1.18f,lev*.38f,(i%2==0)?12:-12);else t.p[1]=pcm(waves[f][(i+3)%10],atk*1.2f,dec*.9f,sus*.78f,rel*1.1f,lev*.34f,cut*.82f,(i%2==0)?12:-12);t.p[0].amp_pan=-12.f-float((i*5)%15);t.p[1].amp_pan=12.f+float((i*7)%15);}
  if((f==1||f==5||f==6||f==7)&&i%3==0){t.unison=true;t.unison_sz=2+i%3;t.uni_det=5.f+float((i*3)%13);}
  if(f==2&&i%4==0){t.mode=1;t.legato=true;t.porto=true;t.porto_t=35.f+float(i*12);}
  if(f==3||f==4)t.rev_sw=false; if(i%4==0&&f!=3&&f!=4)applyMfx(t,1,1+((i+f)%10));
  addP(o,n[f][i],cn[f],cats[f],t);
 }
 return o;
}
