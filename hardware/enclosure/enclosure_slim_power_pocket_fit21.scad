/* Fit21 narrow pocket concept. Millimetres; independent of the Fit18/20 set.
   Print frame: X across, +Y toward top, Z from rear exterior/floor to mating rim.
   Main-case footprint can be explored at 76-80 x 124; it is NOT redesigned here.
   All measured module envelopes include the previous connector/holder reserves.
*/
part="layout"; // pocket, empty, layout, exploded, section, hardware-check, cable-check, screw-check
$fn=64;
sp_eps=0.04;
sp_w=66; sp_l=112; sp_depth=25.5;
sp_wall=2.4; sp_floor=1.6; sp_r=4;
sp_power_p=[4.2,9,6.6]; sp_power_s=[30,70,15];
sp_battery_p=[39.2,9,sp_floor]; sp_battery_s=[22.6,76.4,20.9];
sp_max_p=[8.2,84,4.4]; sp_max_s=[25.45,20.4,11.35];
sp_max_pts=[for(x=[2.5,sp_max_s[0]-2.5],y=[2.5,sp_max_s[1]-2.5])
 [sp_max_p[0]+x,sp_max_p[1]+y]];
sp_mounts=[[3.5,3.5],[62.5,3.5],[3.5,108.5],[62.5,108.5]];
sp_post_d=7; sp_pilot_d=2.5; sp_pilot_depth=8;
sp_switch_y=95.5; sp_switch_p=[51.6,86.5,11.5]; sp_switch_s=[12,18,14];
sp_usb_y=sp_power_p[1]+10.6; // rotate the earlier board/USB relation by 90 degrees
sp_usb_w=13; sp_usb_h=12.9; sp_usb_z=sp_depth-sp_usb_h;
sp_ledge_height=5; sp_bearing=3;
sp_ledge_x=2.4; sp_ledge_length=34;
sp_low_ledge_y=2.4;
sp_low_ledge_l=sp_power_p[1]+sp_bearing-sp_low_ledge_y;
sp_high_ledge_y=sp_power_p[1]+sp_power_s[1]-sp_bearing;
sp_high_ledge_l=6.4;
sp_boxes=[concat(sp_power_p,sp_power_s),concat(sp_battery_p,sp_battery_s),
 concat(sp_max_p,sp_max_s),concat(sp_switch_p,sp_switch_s)];
function sp_separate(a,b)=a[0]+a[3]<=b[0]||b[0]+b[3]<=a[0]||
 a[1]+a[4]<=b[1]||b[1]+b[4]<=a[1]||a[2]+a[5]<=b[2]||b[2]+b[5]<=a[2];
for(i=[0:len(sp_boxes)-1])for(j=[0:len(sp_boxes)-1])if(j>i)
 assert(sp_separate(sp_boxes[i],sp_boxes[j]),str("Component reserves overlap: ",i," / ",j));
assert(abs(sp_power_p[2]-(sp_floor+sp_ledge_height))<0.001,"PCB lands on 5 mm ledges");
assert(sp_ledge_x+sp_ledge_length<sp_battery_p[0],"No board ledges under battery");
assert(abs(sp_battery_p[2]-sp_floor)<0.001,"Holder sits directly on floor");
assert(sp_power_p[1]+sp_bearing==sp_low_ledge_y+sp_low_ledge_l,"Retain lower 3 mm bearing");
assert(sp_high_ledge_y+sp_bearing==sp_power_p[1]+sp_power_s[1],"Retain upper 3 mm bearing");
assert(sp_switch_p[1]>sp_battery_p[1]+sp_battery_s[1],"Switch clears holder");

module sp_round(w,l,h,r){linear_extrude(h)hull()
 for(x=[r,w-r],y=[r,l-r])translate([x,y])circle(r=r);}
module sp_box(p,s,shrink=0){translate(p+[shrink,shrink,shrink])cube(s-[2*shrink,2*shrink,2*shrink]);}
module sp_post(p,z,d,h){translate([p[0],p[1],z])cylinder(d=d,h=h);}
module sp_ports(){
 // USB is on the left long wall, near the bottom; open at the mating rim.
 translate([-sp_eps,sp_usb_y-sp_usb_w/2,sp_usb_z])
  cube([sp_wall+2*sp_eps,sp_usb_w,sp_usb_h+sp_eps]);
 // Retain the measured switch opening; body reserve stays above the holder.
 translate([sp_w-sp_wall-sp_eps,sp_switch_y-14.3/2,sp_depth-8.85])
  cube([sp_wall+2*sp_eps,14.3,8.85+sp_eps]);
}
module sp_wall_recess(p,s,axis,low_side){
 tip=axis==0?[sp_eps,s[1],sp_eps]:[s[0],sp_eps,sp_eps];
 shift=axis==0?[low_side?s[0]-sp_eps:0,0,0]:[0,low_side?s[1]-sp_eps:0,0];
 hull(){
  translate(p+shift)cube(tip);
  translate(p+[0,0,0.8])cube([s[0],s[1],s[2]-1.6]);
  translate(p+shift+[0,0,s[2]-sp_eps])cube(tip);
 }
}
module sp_reliefs(){difference(){union(){
 sp_wall_recess([1.6,10,8],[0.8+sp_eps,sp_l-20,12],0,true);
 sp_wall_recess([sp_w-sp_wall-sp_eps,10,8],[0.8+sp_eps,sp_l-20,12],0,false);
 sp_wall_recess([10,1.6,8],[sp_w-20,0.8+sp_eps,12],1,true);
 sp_wall_recess([10,sp_l-sp_wall-sp_eps,8],[sp_w-20,0.8+sp_eps,12],1,false);
 }
 for(p=sp_mounts)sp_post(p,-sp_eps,14,sp_depth+2*sp_eps);
 translate([-sp_eps,sp_usb_y-sp_usb_w/2-8,-sp_eps])
  cube([sp_wall+2*sp_eps,sp_usb_w+16,sp_depth+2*sp_eps]);
 translate([sp_w-sp_wall-sp_eps,sp_switch_y-14.3/2-8,-sp_eps])
  cube([sp_wall+2*sp_eps,30.3,sp_depth+2*sp_eps]);
}}
module sp_supports(){
 // End ledges follow the rotated PCB. Their 34 mm span never enters the holder bay.
 translate([sp_ledge_x-sp_eps,sp_low_ledge_y-sp_eps,sp_floor-sp_eps])
  cube([sp_ledge_length+sp_eps,sp_low_ledge_l+sp_eps,sp_ledge_height+sp_eps]);
 translate([sp_ledge_x-sp_eps,sp_high_ledge_y,sp_floor-sp_eps])
  cube([sp_ledge_length+sp_eps,sp_high_ledge_l,sp_ledge_height+sp_eps]);
 // Holder is on the floor: low side guides and an end stop only.
 for(x=[37.7,62.1],y=[20,66])translate([x,y,sp_floor-sp_eps])cube([1.2,6,3+sp_eps]);
 translate([46,7.5,sp_floor-sp_eps])cube([9,1.2,3+sp_eps]);
 // MAX uses the earlier measured four support centres, rotated into this bay.
 for(p=sp_max_pts)sp_post(p,sp_floor-sp_eps,4.2,4.4-sp_floor+sp_eps);
}
module sp_pocket(){difference(){union(){
 difference(){sp_round(sp_w,sp_l,sp_depth,sp_r);
  translate([sp_wall,sp_wall,sp_floor])
   sp_round(sp_w-2*sp_wall,sp_l-2*sp_wall,sp_depth,sp_r-sp_wall);}
 for(p=sp_mounts)sp_post(p,0,sp_post_d,sp_depth);
 sp_supports();
}
 sp_ports();sp_reliefs();
 for(p=sp_mounts){
  sp_post(p,sp_depth-sp_pilot_depth,sp_pilot_d,sp_pilot_depth+sp_eps);
  // Same lightened-post principle as Fit18: open floor relief, tapered blind end.
  sp_post(p,-sp_eps,4,15.1+sp_eps);
  translate([p[0],p[1],15.1])cylinder(d1=4,d2=0,h=2);
 }
 for(p=sp_max_pts)sp_post(p,1.2,1.6,3.2+sp_eps);
}}
module sp_hardware(shrink=0){
 color([0.16,0.63,0.30])sp_box(sp_power_p,sp_power_s,shrink);
 color([0.78,0.33,0.58])sp_box(sp_battery_p,sp_battery_s,shrink);
 color([0.12,0.61,0.70])difference(){sp_box(sp_max_p,sp_max_s,shrink);
  for(p=sp_max_pts)sp_post(p,sp_max_p[2]-sp_eps,2.4,sp_max_s[2]+2*sp_eps);}
 color([0.65,0.34,0.17])sp_box(sp_switch_p,sp_switch_s,shrink);
}
module sp_labels(){
 color([1,1,1]){
  translate([19.2,44,21.65])rotate([0,0,90])linear_extrude(0.02)
   text("POWER",size=4,halign="center",valign="center",font="Arial:style=Bold");
  translate([50.5,47.2,22.55])rotate([0,0,90])linear_extrude(0.02)
   text("18650 HOLDER",size=3.5,halign="center",valign="center",font="Arial:style=Bold");
  translate([20.9,94.2,15.80])linear_extrude(0.02)
   text("MAX",size=3.5,halign="center",valign="center",font="Arial:style=Bold");
  translate([57.6,95.5,25.55])rotate([0,0,90])linear_extrude(0.02)
   text("SWITCH",size=2.5,halign="center",valign="center",font="Arial:style=Bold");
 }
}
module sp_cables(shrink=0){
 // Provisional plug/boot, external to the left wall; tongue clears the U-slot.
 sp_box([-20,sp_usb_y-15,11.5],[20,30,14],shrink);
 sp_box([-0.1,sp_usb_y-sp_usb_w/2,sp_usb_z],[sp_wall+0.2,sp_usb_w,sp_usb_h],shrink);
}

echo(pocket_mm=[sp_w,sp_l,sp_depth],cavity_mm=[sp_w-2*sp_wall,sp_l-2*sp_wall],
 battery_on_floor=true,lane_gap_mm=sp_battery_p[0]-sp_power_p[0]-sp_power_s[0],
 battery_rim_clearance_mm=sp_depth-sp_battery_p[2]-sp_battery_s[2],
 power_rim_clearance_mm=sp_depth-sp_power_p[2]-sp_power_s[2],
 max_mount_pitch_mm=[sp_max_s[0]-5,sp_max_s[1]-5],
 usb_opening_mm=[sp_usb_w,sp_usb_h],usb_centre_from_bottom_mm=sp_usb_y,
 holder_switch_gap_mm=sp_switch_p[1]-sp_battery_p[1]-sp_battery_s[1],
 mounts_mm=sp_mounts,old_pocket_unchanged=true,
 prototype="Check module fit, rotated USB location and wiring before printing");

if(part=="pocket"||part=="empty")sp_pocket();
else if(part=="layout"){
 color([0.70,0.76,0.81])sp_pocket();sp_hardware();sp_labels();
}
else if(part=="exploded"){
 color([0.70,0.76,0.81])sp_pocket();
 translate([0,0,32]){sp_hardware();sp_labels();}
}
else if(part=="section")intersection(){union(){color([0.70,0.76,0.81])sp_pocket();sp_hardware();}
 translate([0,0,-1])cube([sp_w,60,sp_depth+3]);}
else if(part=="hardware-check")intersection(){sp_pocket();sp_hardware(0.02);}
else if(part=="cable-check")intersection(){sp_pocket();sp_cables(0.02);}
else if(part=="screw-check")intersection(){sp_pocket();union()
 for(p=sp_mounts)sp_post(p,sp_depth-7.9,2.4,8);}
else assert(false,"Unknown part");
