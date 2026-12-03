/* Fit20 handheld: centered, higher CYD; hidden Heltec; unchanged Fit18 pocket.
   Millimetres. X right, +Y toward antenna end, +Z from front toward pocket.
   Keep the 104 x 124 x 32 mm main body and Fit19 pocket mounting orientation.
   Board envelopes and carrier contact points require physical trial fitting.
*/
use <enclosure_rear_power_pocket_fit19_rotated_back.scad>

part="assembled"; // front, back, carrier, front-view, internal, exploded, hardware-check, joint-check, cable-check, pocket-interface-check
$fn=64;
hh_eps=0.04;
hh_w=104; hh_l=124; hh_depth=32; hh_seam=16;
hh_wall=2.4; hh_skin=1.6; hh_land=2.4; hh_r=7;
hh_case_pts=[[5,5],[99,5],[5,119],[99,119]];
hh_cyd_size=[50,86,9.5];
hh_cyd_xy=[(hh_w-hh_cyd_size[0])/2,24]; // 13 mm up from the old Y=11
hh_cyd_seat=5.7; // retain measured 3.3 mm post above a 2.4 mm land
hh_cyd_pcb_t=1.6;
hh_cyd_pts=[for(x=[4,46],y=[4,82]) hh_cyd_xy+[x,y]];
hh_cyd_usb=[hh_cyd_xy[0]+25,hh_cyd_xy[1],8.3];
hh_carrier_z=10.9; hh_carrier_t=1.6;
hh_carrier_pts=[[22.5,41],[81.5,41],[22.5,98],[81.5,98]];
hh_heltec_p=[28.5,43,12.7]; hh_heltec_s=[25.7,52,15.3];
// Retain the earlier measured NEO board reserve, not the small ATGM placeholder.
// Confirm this envelope and connector locations against the actual GY-NEO8MV2.
hh_gps_p=[59,53,12.7]; hh_gps_s=[36.58,25.93,11.15];
// Patch faces the top wall (+Y), with the backing/coax toward the case centre.
hh_patch_p=[14,113,3.1]; hh_patch_s=[25,7.5,25];
hh_patch_feed_p=[22,110.8,11.1]; hh_patch_feed_s=[9,2.2,9];
hh_speaker_p=[31.6,3.8,18.5]; hh_speaker_s=[40.8,28.2,10.3];
hh_sma_x=88.5; hh_sma_z=20.5;
hh_sma_p=[84,109.6,16]; hh_sma_s=[9,12,10];
hh_boxes=[concat(hh_heltec_p,hh_heltec_s),concat(hh_gps_p,hh_gps_s),
 concat(hh_patch_p,hh_patch_s),concat(hh_patch_feed_p,hh_patch_feed_s),
 concat(hh_speaker_p,hh_speaker_s),concat(hh_sma_p,hh_sma_s)];
function hh_separate(a,b)=a[0]+a[3]<=b[0]||b[0]+b[3]<=a[0]||
 a[1]+a[4]<=b[1]||b[1]+b[4]<=a[1]||a[2]+a[5]<=b[2]||b[2]+b[5]<=a[2];
for(i=[0:len(hh_boxes)-1])for(j=[0:len(hh_boxes)-1])if(j>i)
 assert(hh_separate(hh_boxes[i],hh_boxes[j]),str("Hardware reserves overlap: ",i," / ",j));
assert(abs(hh_cyd_xy[0]+hh_cyd_size[0]/2-hh_w/2)<0.001,"Center CYD across case");
assert(hh_carrier_z>hh_cyd_seat+hh_cyd_pcb_t+2,"Carrier must clear CYD rear components");
assert(hh_heltec_p[2]+hh_heltec_s[2]<hh_depth-hh_land,"Heltec must clear back");

module hh_round(w,l,h,r){linear_extrude(h)hull()
 for(x=[r,w-r],y=[r,l-r])translate([x,y])circle(r=r);}
module hh_outline(inset,z,h){translate([inset,inset,z])
 hh_round(hh_w-2*inset,hh_l-2*inset,h,hh_r-inset);}
module hh_post(p,z,d,h){translate([p[0],p[1],z])cylinder(d=d,h=h);}
module hh_box(p,s,shrink=0){translate(p+[shrink,shrink,shrink])cube(s-[2*shrink,2*shrink,2*shrink]);}
module hh_usb_approach(shrink=0){
 hh_box([hh_cyd_usb[0]-9,-20,hh_cyd_usb[2]-5.5],
        [18,hh_cyd_usb[1]+20,11],shrink);
}
module hh_sma_bore(){translate([hh_sma_x,hh_l-hh_wall-hh_eps,hh_sma_z])
 rotate([-90,0,0])cylinder(d=6.5,h=hh_wall+2*hh_eps);}
module hh_patch_mount(){
 // Open vertical guides. Antenna can be removed before closing the rear.
 // No bridge across the 25 mm patch, and no clamp on the ceramic face.
 for(x=[12.2,39.3])translate([x,112.7,hh_skin-hh_eps])
  cube([1.5,8.85,29.4-hh_skin+hh_eps]);
 translate([12.2,112.7,hh_skin-hh_eps])cube([28.6,8.85,2.8-hh_skin+hh_eps]);
 // Backing-edge stops leave the central feed and coax reserve open.
 for(x=[12.2,37.8])translate([x,111.2,hh_skin-hh_eps])
  cube([3,1.5,29.4-hh_skin+hh_eps]);
}
module hh_front_lip(){difference(){
 difference(){union(){
   hh_outline(hh_wall+0.3,hh_seam-0.8,2.4);
   hull(){hh_outline(hh_wall-0.5,hh_seam-0.8,hh_eps);
    hh_outline(hh_wall+0.3,hh_seam,hh_eps);}
  }
  hh_outline(hh_wall+1.5,hh_seam-0.8-hh_eps,2.5+2*hh_eps);}
 for(p=hh_case_pts)hh_post(p,hh_seam-1,9.2,3);
 // Let the patch face and bulkhead body extend past the small alignment lip.
 hh_box(hh_patch_p-[0.3,0.3,0.3],hh_patch_s+[0.6,0.6,0.6]);
 hh_box(hh_sma_p-[0.3,0.3,0.3],hh_sma_s+[0.6,0.6,0.6]);
 // Keep the bottom USB notch open to the mating seam.
 translate([hh_cyd_usb[0]-9,-hh_eps,2.8])cube([18,5,16]);
}}
module hh_front(){difference(){union(){
 difference(){hh_outline(0,0,hh_seam);hh_outline(hh_wall,hh_skin,hh_seam);}
 for(p=hh_case_pts)hh_post(p,hh_skin-hh_eps,8,hh_seam-hh_skin+hh_eps);
 for(p=hh_cyd_pts){
  hh_post(p,hh_skin-hh_eps,9.6,hh_land-hh_skin+hh_eps);
  hh_post(p,hh_land-hh_eps,6,hh_cyd_seat-hh_land+hh_eps);
 }
 for(p=hh_carrier_pts){
  hh_post(p,hh_skin-hh_eps,8.4,hh_land-hh_skin+hh_eps);
  hh_post(p,hh_land-hh_eps,6,hh_carrier_z-hh_land+hh_eps);
 }
 hh_patch_mount();hh_front_lip();
}
 // One display opening. The Heltec has no exterior window.
 translate([hh_cyd_xy[0]-0.35,hh_cyd_xy[1]+8.22-0.35,-hh_eps])
  hh_round(50.7,69.9,hh_land+2*hh_eps,1);
 for(p=hh_cyd_pts)hh_post(p,hh_cyd_seat-2.8,1.8,2.8+hh_eps);
 for(p=hh_carrier_pts)hh_post(p,hh_carrier_z-5,2.5,5+hh_eps);
 for(p=hh_case_pts)hh_post(p,-hh_eps,3.4,hh_seam+2*hh_eps);
 translate([hh_cyd_usb[0]-9,-hh_eps,2.8])cube([18,hh_wall+2*hh_eps,hh_seam]);
}}

module hh_carrier(){difference(){union(){
 // Flat open frame prints separately, then screws above the CYD.
 for(x=[19.5,96])translate([x,38,hh_carrier_z])cube([3,63,hh_carrier_t]);
 for(y=[38,96])translate([19.5,y,hh_carrier_z])cube([79.5,5,hh_carrier_t]);
 for(p=hh_carrier_pts)hh_post(p,hh_carrier_z,7.2,hh_carrier_t);
 // Heltec edge rails and two open crossbars; tape/insulating pads are required.
 for(x=[26.2,54.5])translate([x,42,hh_carrier_z])cube([2,55,hh_carrier_t]);
 for(y=[47,89])translate([26.2,y,hh_carrier_z])cube([30.3,3,hh_carrier_t]);
 for(x=[26.2,54.5],y=[47,87])translate([x,y,hh_carrier_z])cube([2,6,3.3]);
 // Receiver support stays open under the board centre and connector end.
 for(x=[57.1,95.9])translate([x,51.1,hh_carrier_z])cube([1.6,29.7,hh_carrier_t]);
 for(y=[51.1,79.2])translate([54.5,y,hh_carrier_z])cube([43,1.6,hh_carrier_t]);
 for(y=[56,74])translate([57.1,y,hh_carrier_z])cube([40.4,3,hh_carrier_t]);
 for(x=[57.1,95.9],y=[56,73])translate([x,y,hh_carrier_z])cube([1.6,6,3.3]);
}
 for(p=hh_carrier_pts)hh_post(p,hh_carrier_z-hh_eps,3.2,hh_carrier_t+2*hh_eps);
 // Straps pass around the open crossbars, without small holes in thin rails.
}}

module hh_speaker_mount(){
 // Rear-facing speaker: guide only the outside housing/rim, not the diaphragm.
 for(x=[29.7,72.7],y=[10,23])translate([x,y,18.2])cube([1.6,6,12.3]);
 for(y=[2.6,32.3])translate([47,y,18.2])cube([10,1,12.3]);
}
module hh_back(){difference(){union(){
 // Reuse Fit19 geometry exactly at the pocket interface and case fasteners.
 shell_assembled();hh_speaker_mount();
}
 hh_sma_bore();
 for(x=[37,42,47,52,57,62,67])translate([x,9,hh_depth-hh_land-hh_eps])
  hh_round(2.2,16,hh_land+2*hh_eps,1.1);
}}
module hh_pocket(){back_pocket_orientation()cup_assembled();}
module hh_pocket_hardware(shrink=0){back_pocket_orientation()hardware(shrink);}
module hh_cyd_hardware(shrink=0){
 // Retain the measured PCB seat; the older glass thickness remains provisional.
 hh_box([hh_cyd_xy[0],hh_cyd_xy[1]+8.22,hh_cyd_seat-5.9],[50,69.2,5.9],shrink);
 difference(){hh_box([hh_cyd_xy[0],hh_cyd_xy[1],hh_cyd_seat],[50,86,1.6],shrink);
  for(p=hh_cyd_pts)hh_post(p,hh_cyd_seat-hh_eps,2.4,1.6+2*hh_eps);}
 hh_box([hh_cyd_xy[0]+3,hh_cyd_xy[1]+5,hh_cyd_seat+1.6],[44,76,2],shrink);
}
module hh_speaker_hardware(shrink=0){translate(hh_speaker_p+[shrink,shrink,shrink])
 hh_round(hh_speaker_s[0]-2*shrink,hh_speaker_s[1]-2*shrink,hh_speaker_s[2]-2*shrink,12-shrink);}
module hh_hardware(shrink=0,include_pocket=true){
 color([0.12,0.5,0.85])hh_cyd_hardware(shrink);
 color([0.1,0.64,0.72])hh_box(hh_heltec_p,hh_heltec_s,shrink);
 color([0.95,0.63,0.16]){hh_box(hh_gps_p,hh_gps_s,shrink);
  hh_box(hh_patch_p,hh_patch_s,shrink);hh_box(hh_patch_feed_p,hh_patch_feed_s,shrink);}
 color([0.61,0.36,0.82])hh_speaker_hardware(shrink);
 color([0.48,0.52,0.59])hh_box(hh_sma_p,hh_sma_s,shrink);
 if(include_pocket)hh_pocket_hardware(shrink);
}
module hh_plastic(){hh_front();hh_back();hh_carrier();hh_pocket();}
module hh_back_print(){translate([0,0,hh_depth])mirror([0,0,1])hh_back();}
module hh_carrier_print(){translate([-18.9,-37.4,-hh_carrier_z])hh_carrier();}
module hh_joint_check(){
 intersection(){hh_front();translate([0,0,0.02])hh_back();}
 intersection(){hh_front();translate([0,0,0.02])hh_carrier();}
 intersection(){hh_back();translate([0,0,0.02])hh_carrier();}
 intersection(){hh_back();translate([0,0,0.02])hh_pocket();}
}
module hh_assembled(){
 color([0.73,0.78,0.82])hh_front();
 color([0.59,0.66,0.72])hh_back();
 color([0.27,0.34,0.40])hh_carrier();
 color([0.50,0.58,0.64])hh_pocket();
}

echo(case_mm=[hh_w,hh_l,hh_depth],max_depth_mm=57.5,
 cyd_xy_mm=hh_cyd_xy,cyd_shift_from_old_mm=[20,13],
 lower_screen_margin_mm=hh_cyd_xy[1]+8.22-0.35,
 cyd_pcb_seat_mm=hh_cyd_seat,carrier_cyd_gap_mm=hh_carrier_z-(hh_cyd_seat+1.6+2),
 heltec_rear_clearance_mm=hh_depth-hh_land-hh_heltec_p[2]-hh_heltec_s[2],
 unchanged_pocket="rear-power-pocket-fit18-battery.stl",pocket_orientation_deg=180,
 prototype="Verify actual PCB edge contacts, antenna backing, cables and fasteners");

if(part=="front")hh_front();
else if(part=="back")hh_back_print();
else if(part=="carrier")hh_carrier_print();
else if(part=="assembled")hh_assembled();
else if(part=="front-view"){
 hh_assembled();
 color([0.05,0.20,0.31])hh_cyd_hardware();
}
else if(part=="internal"){
 color([0.73,0.78,0.82,0.35])hh_front();
 color([0.27,0.34,0.40])hh_carrier();hh_hardware(0,false);
}
else if(part=="exploded"){
 translate([-120,0,0])color([0.73,0.78,0.82])hh_front();
 color([0.27,0.34,0.40])hh_carrier();hh_hardware(0,false);
 translate([120,0,0])color([0.59,0.66,0.72])hh_back();
 translate([240,0,0])color([0.50,0.58,0.64])hh_pocket();
 translate([240,0,0])hh_pocket_hardware();
}
else if(part=="hardware-check")intersection(){hh_plastic();hh_hardware(0.02);}
else if(part=="joint-check")hh_joint_check();
else if(part=="cable-check")intersection(){hh_plastic();
 union(){hh_usb_approach(0.02);
  back_pocket_orientation()envelope([61.4,11.6,32],[30,20,14],0.02);}}
else if(part=="pocket-interface-check"){
 // Added back features must not fill or shift any original pocket mating hole.
 intersection(){hh_back();difference(){enlarged_outline(-8,34);enlarged_outline(3,34);}
  union()for(p=[[89.4,115.4],[8.6,115.4],[82.4,29.6],[21.6,29.6]])
   hh_post(p,29.56,3.1,2.5);}
}
else assert(false,"Unknown part");
