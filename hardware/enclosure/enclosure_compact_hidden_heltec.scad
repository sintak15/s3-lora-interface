/* Compact handheld Fit1 body / Fit3 pocket. Millimetres. Matched print set.
   X from left; Y from antenna end; Z from exterior front face.
   Component envelopes and provisional mounts need physical trial fitting.
   Print: exterior faces down, cavities up. No OLED window on the Heltec.
*/
part = "assembled"; // front, rear, pocket, assembled, exploded, front-deck, rear-deck, section, interference, shell-interference
$fn=48;
eps=0.03;
case_w=84; case_l=130; body_depth=38; front_depth=16;
wall=2.4; front_skin=2.4; rear_skin=1.6; corner_r=7;
max_depth=51.5; pocket_projection=max_depth-body_depth;
rail_wall=1.4; edge_fit=0.3; edge_bearing=0.8; keeper=1.2;
lip_fit=0.3; lip_t=1.2; lip_h=1.6;
case_pts=[[5,5],[79,5],[5,125],[79,125]];
case_boss_d=8; case_clearance_d=3.4; case_pilot_d=2.6;
pocket_xy=[2.6,7.6]; pocket_size=[78.8,38.8];
pocket_inner=[74,34]; pocket_floor=max_depth-1.6;
ledge_height=5; ledge_width=8; // Fit3: 8 mm inward projection on both end ledges
pocket_pts=[[13,5],[71,5],[13,49]];
power_p=[7,12,29.9]; power_s=[70,30,15];
charger_x=pocket_xy[0]+pocket_size[0]-15;
charger_width=18;
switch_x=21; switch_z=16; switch_w=14.3; switch_h=8.85;
sma_x=66.5; sma_z=22; sma_d=6.5; // provisional bulkhead panel bore
cyd_p=[17,35,2.7]; cyd_s=[50,86,9.5];
cyd_pcb_z=cyd_p[2]+5.9; cyd_pcb_t=1.6;
cyd_pts=[for(x=[21,63],y=[39,117]) [x,y]];
cyd_usb_x=42; cyd_usb_z=cyd_p[2]+8.5;
antenna_p=[46,8,5.4]; antenna_s=[25,25,8];
antenna_pcb_back=antenna_p[2]+4+1.6;
// The receiver and holder move slightly from the envelope-only concept so
// actual rear supports have solid anchors outside the power-pocket aperture.
heltec_p=[9.5,44,14]; heltec_s=[25.7,52,15.3];
gps_p=[37.6,47,18]; gps_s=[18,18,8]; // provisional receiver PCB
battery_p=[57.2,43.4,14.2]; battery_s=[22.6,76.4,20.9];
speaker_p=[11,98,18]; speaker_s=[40.8,28.2,10.3];
max_p=[11,16,16]; max_s=[20.4,25.45,11.35];
sma_p=[62,4.2,17]; sma_s=[9,12,10];
switch_p=[12,2.4,9]; switch_s=[18,12,14];
boxes=[concat(cyd_p,cyd_s),concat(antenna_p,antenna_s),
 concat(heltec_p,heltec_s),concat(gps_p,gps_s),concat(battery_p,battery_s),
 concat(speaker_p,speaker_s),concat(max_p,max_s),concat(power_p,power_s),
 concat(sma_p,sma_s),concat(switch_p,switch_s)];
function separate(a,b,g=0)=a[0]+a[3]+g<=b[0]||b[0]+b[3]+g<=a[0]||
 a[1]+a[4]+g<=b[1]||b[1]+b[4]+g<=a[1]||
 a[2]+a[5]+g<=b[2]||b[2]+b[5]+g<=a[2];
for(i=[0:len(boxes)-1])for(j=[0:len(boxes)-1])if(j>i)
 assert(separate(boxes[i],boxes[j]),str("Component envelopes overlap: ",i," / ",j));
assert(abs(power_p[2]+power_s[2]-(pocket_floor-ledge_height))<0.001,"Power PCB must land on ledges");

module rounded(w,l,h,r=2){
 linear_extrude(h) hull()for(x=[r,w-r],y=[r,l-r])translate([x,y])circle(r=r);
}
module outline(inset,z,h){translate([inset,inset,z])
 rounded(case_w-2*inset,case_l-2*inset,h,max(0.5,corner_r-inset));}
module ring(inset,z,h,t){difference(){outline(inset,z,h);outline(inset+t,z-eps,h+2*eps);}}
module post(p,z,d,h){translate([p[0],p[1],z])cylinder(d=d,h=h);}
module envelope(p,s,shrink=0){translate(p+[shrink,shrink,shrink])cube(s-[2*shrink,2*shrink,2*shrink]);}
module pocket_outline(inset,z,h){translate([pocket_xy[0]+inset,pocket_xy[1]+inset,z])
 rounded(pocket_size[0]-2*inset,pocket_size[1]-2*inset,h,max(0.6,4-inset));}
module pocket_aperture(z,h){pocket_outline(wall-edge_fit,z,h);}

module ports(){
 // Two half-notches meet around the measured switch body at the case seam.
 translate([switch_x-switch_w/2,-eps,switch_z-switch_h/2])cube([switch_w,4.1+eps,switch_h]);
 translate([sma_x,-eps,sma_z])rotate([-90,0,0])cylinder(d=sma_d,h=4.1+eps);
 // CYD USB: generous tunnel through the lower wall to the board connector.
 translate([cyd_usb_x-9,cyd_p[1]+cyd_s[1]-eps,cyd_usb_z-5.5])cube([18,case_l-(cyd_p[1]+cyd_s[1])+2*eps,11]);
}
module top_reinforcement(z,h){intersection(){
 union(){
  // Keep reinforcement above the seam lip, clear of the front half.
  translate([sma_x-7,wall-eps,front_depth+1.3])cube([14,1.6+eps,sma_z+7-(front_depth+1.3)]);
 }
 translate([0,0,z])cube([case_w,10,h]);
}}

module entry_keeper(edge,inside,y,z0,z1,low_entry=true){
 // Ramped entry lets an edge be tilted under one side and the other seated
 // gently past the free PETG rail. The bearing face remains flat.
 translate([0,y+6,0])rotate([90,0,0])linear_extrude(6)
  polygon([[edge,z0],[edge,z1],[inside,low_entry?z1:z0]]);
}
// Edge channels with chamfered entry, loaded before the case is closed.
// Keepers bear only on provisional clear PCB/holder margins; never on chips.
module channel_pair(p,s,ys,from_front=false,rail_t=rail_wall){
 seat=p[2]-0.2; back=p[2]+s[2]+edge_fit;
 min_z=seat-keeper; max_z=from_front?back+keeper:body_depth-rear_skin;
 for(y=ys)for(side=[0,1]){
  rail_x=side?p[0]+s[0]+edge_fit:p[0]-edge_fit-rail_t;
  inward_x=side?p[0]+s[0]-edge_bearing:p[0]-edge_fit;
  difference(){
   union(){
    translate([rail_x,y,from_front?front_skin-eps:min_z])
     cube([rail_t,6,from_front?max_z-front_skin+eps:max_z-min_z+eps]);
    // 0.8 mm short keepers are the only horizontal overhangs.
    if(from_front)translate([inward_x,y,min_z])cube([edge_fit+edge_bearing,6,keeper]);
    else entry_keeper(side?p[0]+s[0]+edge_fit+eps:p[0]-edge_fit-eps,
      side?p[0]+s[0]-edge_bearing:p[0]+edge_bearing,y,min_z,seat,true);
    if(from_front)entry_keeper(side?p[0]+s[0]+edge_fit+eps:p[0]-edge_fit-eps,
      side?p[0]+s[0]-edge_bearing:p[0]+edge_bearing,y,back,max_z,false);
    else translate([inward_x,y,back])cube([edge_fit+edge_bearing,6,max_z-back+eps]);
   }
   // Small lateral safety-tie holes are optional on accessible outer rails.
   translate([rail_x-eps,y+1.3,p[2]+2])cube([rail_t+2*eps,3.4,1.4]);
  }
 }
}
module rear_stop(p,s,width=5){
 // The end stop is outside the part's bounding box and joins the rear floor.
 translate([p[0]+s[0]/2-width/2,p[1]+s[1]+edge_fit,p[2]-0.2-keeper])
  cube([width,1.2,body_depth-rear_skin-(p[2]-0.2-keeper)+eps]);
}
module front_mounts(){
 for(p=cyd_pts)post(p,front_skin-eps,5.6,cyd_pcb_z-front_skin+eps);
 // MAX supports remain above the CYD footprint; the lower PCB overhang is free.
 channel_pair(max_p,max_s,[17,28],true);
 translate([10,41.75,front_skin-eps])cube([4,1.2,28.85-front_skin+eps]);
 // GPS antenna: open centre for the feed, padded rear PCB-edge keepers.
 // Fit uses 0.8 mm insulating foam on PCB backing; ceramic face is not clamped.
 for(side=[0,1])for(y=[10,26]){
  x=side?antenna_p[0]+antenna_s[0]+edge_fit:antenna_p[0]-edge_fit-rail_wall;
  translate([x,y,front_skin-eps])cube([rail_wall,5,antenna_pcb_back+0.8+keeper-front_skin+eps]);
  xx=side?antenna_p[0]+antenna_s[0]-edge_bearing:antenna_p[0]-edge_fit;
  if(!side)translate([xx,y,antenna_pcb_back+0.8])cube([edge_fit+edge_bearing,5,keeper]);
 }
 translate([47,6.5,front_skin-eps])cube([23,1.2,antenna_pcb_back+0.8-front_skin+eps]);
 // Closing the front blocks each rear channel's open loading end.
 // Stops sit outside the CYD's XY footprint or behind its rear components.
 translate([10,42.4,front_skin-eps])cube([5,1.2,21-front_skin+eps]);
 translate([74,41.9,front_skin-eps])cube([4,1.2,23-front_skin+eps]);
}
module rear_mounts(){
 channel_pair(heltec_p,heltec_s,[45,89]);rear_stop(heltec_p,heltec_s,5);
 channel_pair(gps_p,gps_s,[48,59],rail_t=1.0);rear_stop(gps_p,gps_s,4);
 // Keep the battery's first support below the charger cable relief.
 channel_pair(battery_p,battery_s,[66,105],rail_t=1.0);rear_stop(battery_p,battery_s,5);
 // Oval housing: keepers contact the straight middle side rims, not corners.
 channel_pair(speaker_p,speaker_s,[109]);rear_stop(speaker_p,speaker_s,6);
 translate([speaker_p[0]+speaker_s[0]/2-3,speaker_p[1]-edge_fit-1.2,speaker_p[2]-0.2-keeper])
  cube([6,1.2,body_depth-rear_skin-(speaker_p[2]-0.2-keeper)+eps]);
}
module front_assembled(){difference(){union(){
 difference(){outline(0,0,front_depth);outline(wall,front_skin,front_depth);}
 for(p=case_pts)post(p,front_skin-eps,case_boss_d,front_depth-front_skin+eps);
 top_reinforcement(0,front_depth);front_mounts();
}
 // One touchscreen aperture. GPS is behind unbroken plastic; no Heltec window.
 translate([cyd_p[0]-0.35,cyd_p[1]+8.22-0.35,-eps])rounded(50.7,69.9,front_skin+2*eps,1);
 for(p=cyd_pts)post(p,front_skin-0.8,1.8,cyd_pcb_z-front_skin+1+eps);
 for(p=case_pts)post(p,-eps,case_clearance_d,front_depth+2*eps);
 ports();
}}
module rear_lip(){
 // Tapered root joins the inset male lip to the rear wall.
 difference(){
  union(){
   ring(wall+lip_fit,front_depth-lip_h,lip_h+eps,lip_t);
   difference(){
    outline(wall-0.5,front_depth,1.2);
    hull(){outline(wall+lip_fit+lip_t,front_depth-eps,eps);outline(wall,front_depth+1.2,eps);}
   }
  }
  for(p=case_pts)post(p,front_depth-lip_h-eps,case_boss_d+1.2,lip_h+1.3+2*eps);
  // Body is wider than the panel opening; clear its shoulders behind the lip.
  envelope(switch_p-[0.3,0.3,0.3],switch_s+[0.6,0.6,0.6]);
 }
}
module rear_assembled(){difference(){union(){
 difference(){outline(0,front_depth,body_depth-front_depth);outline(wall,front_depth-eps,body_depth-rear_skin-front_depth+eps);}
 for(p=case_pts)post(p,front_depth,case_boss_d,body_depth-rear_skin-front_depth+eps);
 rear_lip();top_reinforcement(front_depth,body_depth-front_depth);rear_mounts();
 // Full-thickness pads at the three pocket screw locations.
 for(p=pocket_pts)post(p,body_depth-2.4,8.6,2.4);
}
 pocket_aperture(body_depth-rear_skin-eps,rear_skin+2*eps);
 // Cable housing may extend slightly below the pocket mating plane.
 translate([charger_x-charger_width/2,44,body_depth-rear_skin-eps])cube([charger_width,16,rear_skin+2*eps]);
 for(p=case_pts)post(p,front_depth-eps,case_pilot_d,18.4+eps);
 for(p=pocket_pts)post(p,body_depth-2.5,2.3,2.6);
 // Lower rear grille remains clear of the upper power pocket.
 for(x=[17,22,27,32,37,42,47])
  translate([x,103,body_depth-rear_skin-eps])rounded(2.2,18,rear_skin+2*eps,1.1);
 ports();
}}
module pocket_assembled(){difference(){union(){
 difference(){pocket_outline(0,body_depth,pocket_projection);
  pocket_outline(wall,body_depth-eps,pocket_projection-1.6+eps);
 }
 for(p=pocket_pts){
  post(p,body_depth,6,pocket_projection);
  hull(){post(p,body_depth,3,pocket_projection);
   post([p[0],p[1]<20?pocket_xy[1]:pocket_xy[1]+pocket_size[1]],body_depth,3,pocket_projection);}
 }
 // Both ledges remain 5 mm high; Fit3 projects each 8 mm into the cavity.
 for(x=[pocket_xy[0]+wall-eps,pocket_xy[0]+wall+pocket_inner[0]-ledge_width])
  translate([x,pocket_xy[1]+wall-eps,pocket_floor-ledge_height])
   cube([ledge_width+eps,pocket_inner[1]+2*eps,ledge_height+eps]);
}
 // Full U: mating rim to floor, without a lintel or oval-height restriction.
 translate([charger_x-charger_width/2,pocket_xy[1]+pocket_size[1]-wall-eps,body_depth-eps])
  cube([charger_width,wall+2*eps,pocket_floor-body_depth+eps]);
 for(p=pocket_pts)post(p,body_depth-eps,1.6,8+eps);
}}

module cyd_hardware(shrink=0){
 envelope([17,43.22,2.7],[50,69.2,5.9],shrink);
 difference(){envelope([17,35,cyd_pcb_z],[50,86,cyd_pcb_t],shrink);
  for(p=cyd_pts)post(p,cyd_pcb_z-eps,2.4,cyd_pcb_t+2*eps);
 }
 envelope([20,40,cyd_pcb_z+cyd_pcb_t],[44,76,2],shrink);
}
module antenna_hardware(shrink=0){
 envelope(antenna_p,[25,25,4],shrink);
 envelope(antenna_p+[0,0,4],[25,25,1.6],shrink);
 envelope(antenna_p+[8,8,5.6],[9,9,2.4],shrink);
}
module speaker_hardware(shrink=0){
 translate(speaker_p+[shrink,shrink,shrink])
  rounded(speaker_s[0]-2*shrink,speaker_s[1]-2*shrink,speaker_s[2]-2*shrink,12-shrink);
}
module hardware(shrink=0){
 color([0.12,0.5,0.85])cyd_hardware(shrink);
 color([0.95,0.63,0.16])antenna_hardware(shrink);
 color([0.1,0.64,0.72])envelope(heltec_p,heltec_s,shrink);
 color([0.95,0.63,0.16])envelope(gps_p,gps_s,shrink);
 color([0.83,0.32,0.59])envelope(battery_p,battery_s,shrink);
 color([0.61,0.36,0.82])speaker_hardware(shrink);
 color([0.18,0.67,0.36])envelope(max_p,max_s,shrink);
 color([0.18,0.67,0.36])envelope(power_p,power_s,shrink);
 color([0.48,0.52,0.59]){envelope(sma_p,sma_s,shrink);envelope(switch_p,switch_s,shrink);}
}
module assembled(){
 color([0.75,0.79,0.83])front_assembled();
 color([0.65,0.71,0.76])rear_assembled();
 color([0.58,0.65,0.71])pocket_assembled();
}
module rear_print(){translate([0,0,body_depth])mirror([0,0,1])rear_assembled();}
module pocket_print(){translate([-pocket_xy[0],-2,max_depth])mirror([0,0,1])pocket_assembled();}
echo(case_mm=[case_w,case_l,body_depth],maximum_mm=max_depth,pocket_projection_mm=pocket_projection,
     pcb_ledge_mm=[ledge_width,pocket_inner[1],ledge_height],
     charger_u_slot_mm=[charger_width,pocket_floor-body_depth],
     case_screw="M3 x 25 trial, verify engagement",pocket_screw="M2 x 8 trial",
     prototype="Envelope and mounting fit checks required");
if(part=="front")front_assembled();
else if(part=="rear")rear_print();
else if(part=="pocket")pocket_print();
else if(part=="assembled")assembled();
else if(part=="exploded"){
 translate([-105,0,0])color([0.75,0.79,0.83])front_assembled();
 color([0.65,0.71,0.76])rear_assembled();
 translate([105,0,0])color([0.58,0.65,0.71])pocket_assembled();hardware();
}
else if(part=="front-deck"){
 color([0.75,0.79,0.83])front_assembled();
 color([0.12,0.5,0.85])cyd_hardware();
 color([0.95,0.63,0.16])antenna_hardware();
 color([0.18,0.67,0.36])envelope(max_p,max_s);
}
else if(part=="rear-deck"){
 color([0.65,0.71,0.76])rear_assembled();
 color([0.1,0.64,0.72])envelope(heltec_p,heltec_s);
 color([0.95,0.63,0.16])envelope(gps_p,gps_s);
 color([0.83,0.32,0.59])envelope(battery_p,battery_s);
 color([0.61,0.36,0.82])speaker_hardware();
}
else if(part=="section")intersection(){union(){assembled();hardware();}translate([42,-10,-1])cube([50,150,60]);}
else if(part=="interference")intersection(){union(){front_assembled();rear_assembled();pocket_assembled();}hardware(0.02);}
else if(part=="shell-interference")union(){
 intersection(){front_assembled();translate([0,0,0.02])rear_assembled();}
 intersection(){front_assembled();translate([0,0,0.02])pocket_assembled();}
 intersection(){rear_assembled();translate([0,0,0.02])pocket_assembled();}
}
else assert(false,"Unknown part");
