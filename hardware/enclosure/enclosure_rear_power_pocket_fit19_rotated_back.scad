/* Two-piece, low-support rear prototype. Millimetres.
   +Y is antenna/switch end. Main body 32; maximum assembled depth 57.5.
   fit19: back-plate pocket-hole pattern rotated 180 degrees; pocket geometry unchanged.
   Board ledges are 8 wide x 34 long x 5 high; 3 mm PCB end bearing. Matched replacement back.
   Flat exterior faces on bed. Ports and board retention remain pending fit.
*/
part = "shell"; // [layout,shell,cup,assembled,interference,fit-check,cable-check,layout-top]
$fn = 64;
eps = 0.04;
case_w = 104;
case_l = 124;
body_depth = 32;
front_depth = 16;
wall = 2.4;
skin = 2.4;
power_size = [70,30,15];
power_xy = [17,35];
pocket_xy = [10.6,32.6];
pocket_size = [82.8,78.8];
pocket_extra = 25.5; // 20.9 mm holder + 1.6 mm floor + 3 mm clearance
max_depth = body_depth+pocket_extra;
locator_depth = 3;
locator_inset = 0.9;
fit = 0.3; // per side, verify with material/printer
boss_d = 7;
pilot_d = 2.5; // M3 pilot starting point; verify printed screw fit
clearance_d = 3.2; // M3 pass-through clearance in the matching back
case_pts = [[5,5],[99,5],[5,119],[99,119]];
// Upper pair retained; lower pair follows the marked pocket corners.
// The right lower post is slightly outboard to keep the USB approach clear.
cup_pts = [[14.6,28.6],[95.4,28.6],[21.6,114.4],[82.4,114.4]];
// Rotate about the opening, not about the main case or the asymmetric screw pattern.
back_pattern_center = [pocket_xy[0]+pocket_size[0]/2,pocket_xy[1]+pocket_size[1]/2];
back_cup_pts = [for(p=cup_pts) [2*back_pattern_center[0]-p[0],2*back_pattern_center[1]-p[1]]];



module rounded(w,l,h,r) {
 hull() for(x=[r,w-r],y=[r,l-r]) translate([x,y,0]) cylinder(r=r,h=h);
}
module outline(inset,h) {
 translate([pocket_xy[0]+inset,pocket_xy[1]+inset,0])
  rounded(pocket_size[0]-2*inset,pocket_size[1]-2*inset,h,max(1,4-inset));
}
// Matching corner mounts replace the internal bridge and bottom-centre mount.
// The main case outline and four case screw centres remain unchanged.
// No collar: a larger cavity cannot retain the original collar wall thickness.
fit_growth = 2;
charger_notch_width = 13; // Fit15 width 18 mm minus requested 5 mm; same centre
charger_fill_top = 0; // remove bridge: USB access opens at the mating rim
charger_fill_bottom = 11; // Fit15 lower fill 5 mm + requested 6 mm
charger_window_height = pocket_extra-1.6-charger_fill_top-charger_fill_bottom;

assert(charger_window_height > 0, "USB window must remain open");
charger_from_outside_end = 18; // preserves prior USB X position after widening symmetrically
charger_center_x = pocket_xy[0]+pocket_size[0]+fit_growth/2-charger_from_outside_end;
// Switch body 14 x 8.55; 0.15 mm fitting allowance per side.
switch_notch_width = 14.3;
switch_notch_depth = 8.85;
switch_center_y = 74.5; // high-X wall, in the board/holder gap
battery_size = [76.4,22.6,20.9]; // existing project holder envelope; verify actual part
battery_xy = [13.8,84];
switch_body_size = [12,18,14]; // provisional internal/wiring reserve
module enlarged_outline(inset,h) {
 translate([pocket_xy[0]-fit_growth/2+inset,
            pocket_xy[1]-fit_growth/2+inset,0])
  rounded(pocket_size[0]+fit_growth-2*inset,
          pocket_size[1]+fit_growth-2*inset,h,max(1,4-inset));
}
// Keep original 2.4 mm mounting rims, thin only broad panel interiors.
module panel_thinning() {
 difference() {
  translate([wall,wall,body_depth-skin-eps])
   rounded(case_w-2*wall,case_l-2*wall,0.8+eps,7-wall);
  translate([0,0,body_depth-skin-2*eps]) outline(-2,1+4*eps);
  for(p=case_pts) translate([p[0],p[1],body_depth-skin-2*eps]) cylinder(d=12,h=1+4*eps);
  for(p=back_cup_pts) translate([p[0],p[1],body_depth-skin-2*eps]) cylinder(d=10,h=1+4*eps);
 }
}
module shell_full() {
 difference() {
  union() {
   difference() {
    union() {
     difference() {
      translate([0,0,front_depth]) rounded(case_w,case_l,body_depth-front_depth,7);
      translate([wall,wall,front_depth-eps])
       rounded(case_w-2*wall,case_l-2*wall,body_depth-skin-front_depth+eps,7-wall);
     }
     for(p=case_pts) translate([p[0],p[1],front_depth])
      cylinder(d=8,h=body_depth-skin-front_depth+eps);
    }
    panel_thinning();
    // Expanded opening follows the new pocket; a 2 mm bearing rim remains.
    translate([0,0,body_depth-skin-eps]) enlarged_outline(wall-0.4,skin+2*eps);
   }
   // Reinforce the new corner holes without a bridge across the opening.
   for(p=back_cup_pts) translate([p[0],p[1],body_depth-skin]) cylinder(d=10,h=skin);
  }
  for(p=back_cup_pts) translate([p[0],p[1],body_depth-skin-eps])
   cylinder(d=clearance_d,h=skin+2*eps);
  for(p=case_pts) translate([p[0],p[1],front_depth-eps])
   cylinder(d=2.6,h=body_depth-skin-front_depth-1+eps);
 }
}
active_cup_pts = cup_pts;
assert(len(active_cup_pts)==4,"Four corner mounting posts required");
print_origin_x = min(pocket_xy[0]-fit_growth/2,min([for(p=active_cup_pts) p[0]-boss_d/2]));
print_origin_y = min(pocket_xy[1]-fit_growth/2,min([for(p=active_cup_pts) p[1]-boss_d/2]));
usb_cable_size = [30,20,14]; // provisional external plug/boot approach, not the tongue
usb_cable_p = [charger_center_x-usb_cable_size[0]/2,
               pocket_xy[1]-fit_growth/2-usb_cable_size[1],
               max(body_depth,body_depth+charger_fill_top-(usb_cable_size[2]-charger_window_height)/2)];
lower_cup_pts = [for(p=active_cup_pts) if(p[1]<pocket_xy[1]-fit_growth/2) p];
usb_post_clearance = min([for(p=lower_cup_pts)
 max(usb_cable_p[0]-(p[0]+boss_d/2),p[0]-boss_d/2-usb_cable_p[0]-usb_cable_size[0])]);
assert(usb_post_clearance>=0.5-0.001,"Corner posts must remain clear of USB boot approach");
// Open USB U-slot; narrower by 5 mm, with its centre unchanged.
module charger_opening() {
 translate([charger_center_x-charger_notch_width/2,
            pocket_xy[1]-fit_growth/2-eps,body_depth+charger_fill_top-eps])
  cube([charger_notch_width,wall+2*eps,charger_window_height+eps]);
}
module switch_opening() {
 // Move the original U slot to the opposite short wall, between the two rows.
 translate([pocket_xy[0]+pocket_size[0]+fit_growth/2-wall-eps,
            switch_center_y-switch_notch_width/2,body_depth-eps])
  cube([wall+2*eps,switch_notch_width,switch_notch_depth+eps]);
}
module cup_without_ledges() {
 difference() {
  union() {
   translate([0,0,body_depth]) enlarged_outline(0,pocket_extra);
   // Collar removed; screws locate this cup on the existing back plate.
   // Full-height bosses and ribs start on bed with cup; no floating ears.
   for(p=active_cup_pts) {
    translate([p[0],p[1],body_depth]) cylinder(d=boss_d,h=pocket_extra);
    hull() {
     translate([p[0],p[1],body_depth]) cylinder(d=3,h=pocket_extra);
     anchor = p[1]<pocket_xy[1]-fit_growth/2 ?
      [min(max(p[0],pocket_xy[0]-fit_growth/2+wall/2),
           pocket_xy[0]+pocket_size[0]+fit_growth/2-wall/2),pocket_xy[1]-fit_growth/2+5] :
      [p[0],pocket_xy[1]+pocket_size[1]];
     translate([anchor[0],anchor[1],body_depth]) cylinder(d=3,h=pocket_extra);
    }
   }
  }
  translate([0,0,body_depth-locator_depth-eps])
   enlarged_outline(wall,pocket_extra+locator_depth-skin+eps);
  // Roof 1.6 mm inside the original 2.4 mm perimeter wall.
  translate([0,0,max_depth-skin-eps]) enlarged_outline(wall,0.8+2*eps);
  charger_opening();
  switch_opening();
  for(p=active_cup_pts) {
   translate([p[0],p[1],body_depth-eps]) cylinder(d=pilot_d,h=8+eps);
   // Open relief on print-bed side; tapered end closes without a flat ceiling.
   // Retain the 8 mm bore depth and 0.4 mm separation before the relief.
   translate([p[0],p[1],body_depth+8.4]) cylinder(d1=0,d2=4,h=2);
   translate([p[0],p[1],body_depth+10.4-eps]) cylinder(d=4,h=pocket_extra-10.4+2*eps);
  }
 }
}
// PCB end supports grow with cavity width to preserve the same end bearing.
ledge_height = 5;
pcb_end_bearing = 3; // actual overlap under each end of the 70 mm board
interior_floor_z = max_depth-1.6;
inner_x = pocket_xy[0]-fit_growth/2+wall;
inner_y = pocket_xy[1]-fit_growth/2+wall;
inner_w = pocket_size[0]+fit_growth-2*wall;
ledge_width = pcb_end_bearing+(inner_w-power_size[0])/2;
inner_l = pocket_size[1]+fit_growth-2*wall;
ledge_length = 34; // stop at the original length; no ledges under the battery
board_left_bearing = inner_x+ledge_width-power_xy[0];
board_right_bearing = power_xy[0]+power_size[0]-(inner_x+inner_w-ledge_width);
holder_end_clearance = [battery_xy[0]-inner_x,
                       inner_x+inner_w-battery_xy[0]-battery_size[0]];
assert(abs(board_left_bearing-pcb_end_bearing)<0.001 &&
       abs(board_right_bearing-pcb_end_bearing)<0.001,"PCB end bearing must be preserved");
assert(min(holder_end_clearance)>=1.8-0.001,"Holder needs 1.8 mm end clearance");
module cup_full() {
 difference() {
 union() {
  cup_without_ledges();
  // Join each board ledge to the floor and walls; stop before the battery row.
  for(x=[inner_x-eps,inner_x+inner_w-ledge_width])
   translate([x,inner_y-eps,interior_floor_z-ledge_height])
    cube([ledge_width+eps,ledge_length+2*eps,ledge_height+eps]);
 }
 // Keep the complete USB window clear through the ledge/wall overlap.
 charger_opening();
 }
}
// Shallow recesses reduce broad wall panels to 1.6 mm; preserve outer surfaces.
light_wall = 1.6;
relief_taper = 0.8; // 45-degree returns avoid adding flat overhangs
module wall_recess(p,s,axis,low_side) {
 tip = axis==0 ? [eps,s[1],eps] : [s[0],eps,eps];
 shift = axis==0 ? [low_side ? s[0]-eps : 0,0,0] :
                   [0,low_side ? s[1]-eps : 0,0];
 hull() {
  translate(p+shift) cube(tip);
  translate(p+[0,0,relief_taper]) cube([s[0],s[1],s[2]-2*relief_taper]);
  translate(p+shift+[0,0,s[2]-eps]) cube(tip);
 }
}
module back_wall_reliefs() {
 z = front_depth+3;
 h = body_depth-skin-2-z;
 d = wall-light_wall+eps;
 wall_recess([light_wall,14,z],[d,case_l-28,h],0,true);
 wall_recess([case_w-wall-eps,14,z],[d,case_l-28,h],0,false);
 wall_recess([14,light_wall,z],[case_w-28,d,h],1,true);
 wall_recess([14,case_l-wall-eps,z],[case_w-28,d,h],1,false);
}
module cup_wall_reliefs() {
 z = body_depth+3;
 h = interior_floor_z-ledge_height-2-z;
 d = wall-light_wall+eps;
 x0 = pocket_xy[0]-fit_growth/2;
 y0 = pocket_xy[1]-fit_growth/2;
 w = pocket_size[0]+fit_growth;
 l = pocket_size[1]+fit_growth;
 difference() {
  union() {
   wall_recess([x0+light_wall,y0+10,z],[d,l-20,h],0,true);
   wall_recess([x0+w-wall-eps,y0+10,z],[d,l-20,h],0,false);
   wall_recess([x0+10,y0+light_wall,z],[w-20,d,h],1,true);
   wall_recess([x0+10,y0+l-wall-eps,z],[w-20,d,h],1,false);
  }
  // Protect full wall thickness around posts and their roots.
  for(p=active_cup_pts) translate([p[0],p[1],body_depth-eps])
   cylinder(d=14,h=pocket_extra+2*eps);
  // Preserve both port surrounds and the requested lower USB wall.
  translate([charger_center_x-charger_notch_width/2-10,y0-eps,body_depth-eps])
   cube([charger_notch_width+20,wall+2*eps,pocket_extra+2*eps]);
  translate([x0+w-wall-eps,switch_center_y-switch_notch_width/2-8,body_depth-eps])
   cube([wall+2*eps,switch_notch_width+16,pocket_extra+2*eps]);
 }
}
module shell_assembled() { difference(){shell_full();back_wall_reliefs();} }
module cup_assembled() { difference(){cup_full();cup_wall_reliefs();} }
module shell_print() {
 translate([0,0,body_depth]) mirror([0,0,1]) shell_assembled();
}
module cup_print() {
 translate([-print_origin_x,-print_origin_y,max_depth]) mirror([0,0,1]) cup_assembled();
}
// Component volumes run from their support plane toward the main enclosure.
power_support_z = interior_floor_z-ledge_height;
power_p = [power_xy[0],power_xy[1],power_support_z-power_size[2]];
battery_p = [battery_xy[0],battery_xy[1],interior_floor_z-battery_size[2]];
switch_body_p = [inner_x+inner_w-switch_body_size[0],
                 switch_center_y-switch_body_size[1]/2,body_depth];
function separate(a,as,b,bs) = a[0]+as[0]<=b[0] || b[0]+bs[0]<=a[0] ||
 a[1]+as[1]<=b[1] || b[1]+bs[1]<=a[1] || a[2]+as[2]<=b[2] || b[2]+bs[2]<=a[2];
assert(separate(power_p,power_size,battery_p,battery_size),"Board and holder overlap");
assert(separate(power_p,power_size,switch_body_p,switch_body_size),"Switch overlaps board");
assert(separate(battery_p,battery_size,switch_body_p,switch_body_size),"Switch overlaps holder");
assert(battery_p[2]>=body_depth+2,"Holder must clear main back");
assert(battery_xy[0]>=inner_x && battery_xy[0]+battery_size[0]<=inner_x+inner_w,"Holder length exceeds cavity");
module envelope(p,s,shrink=0){translate(p+[shrink,shrink,shrink])cube(s-[2*shrink,2*shrink,2*shrink]);}
module hardware(shrink=0){
 color([0.16,0.65,0.28])envelope(power_p,power_size,shrink);
 color([0.24,0.42,0.85])envelope(battery_p,battery_size,shrink);
 color([0.72,0.25,0.15])envelope(switch_body_p,switch_body_size,shrink);
}
// Existing pocket is placed in the opposite orientation for assembly checks only.
// cup_print() remains the original Fit18 print geometry.
module back_pocket_orientation() {
 translate([2*back_pattern_center[0],2*back_pattern_center[1],0])
 rotate([0,0,180]) children();
}
module back_hole_void_check() {
 intersection() {
  shell_assembled();
  union() for(p=back_cup_pts) translate([p[0],p[1],body_depth-skin-eps])
   cylinder(d=clearance_d-0.1,h=skin+2*eps);
 }
}
module old_hole_fill_check() {
 difference() {
  union() for(p=cup_pts) translate([p[0],p[1],body_depth-1.2]) cylinder(d=2,h=1);
  shell_assembled();
 }
}
echo(body_depth_mm=body_depth,max_assembled_depth_mm=max_depth,
 pocket_cavity_mm=[inner_w,inner_l],pocket_projection_mm=pocket_extra,
 board_ledge_mm=[ledge_width,ledge_length,ledge_height],
 board_end_bearing_mm=[board_left_bearing,board_right_bearing],
 holder_end_clearance_mm=holder_end_clearance,
 pocket_screws=len(active_cup_pts),pocket_post_xy=active_cup_pts,
 back_rotation_center_mm=back_pattern_center,back_hole_xy=back_cup_pts,back_rotation_deg=180,
 pocket_post_bore_mm=pilot_d,back_clearance_mm=clearance_d,
 usb_approach_post_gap_mm=usb_post_clearance,
 holder_mm=battery_size,holder_on_floor=true,
 minimum_relieved_wall_mm=light_wall,floor_mm=1.6,
 charger_window_mm=[charger_notch_width,charger_window_height],
 charger_fill_bands_mm=[charger_fill_top,charger_fill_bottom],
 switch_wall="high X",switch_centre_y_mm=switch_center_y,
 prototype="Verify actual holder, switch body and PCB clear end margins");
if(part=="shell") shell_print();
else if(part=="cup") cup_print();
else if(part=="layout") { shell_print(); translate([case_w+10,0,0]) cup_print(); }
else if(part=="interference") intersection(){shell_assembled();translate([0,0,0.02])back_pocket_orientation()cup_assembled();}
else if(part=="fit-check") intersection(){union(){shell_assembled();back_pocket_orientation()cup_assembled();}back_pocket_orientation()hardware(0.02);}
else if(part=="cable-check") intersection(){union(){shell_assembled();back_pocket_orientation()cup_assembled();}back_pocket_orientation()envelope(usb_cable_p,usb_cable_size,0.02);}
else if(part=="hole-check")back_hole_void_check();
else if(part=="old-hole-check")old_hole_fill_check();
else if(part=="layout-top") {
 translate([-print_origin_x,-print_origin_y,max_depth])
 mirror([0,0,1]) {cup_assembled();hardware();}
}
else if(part=="assembled") {
 color([0.45,0.5,0.55])shell_assembled();
 color([0.65,0.7,0.75,0.55])back_pocket_orientation()cup_assembled();
 back_pocket_orientation()hardware();
} else assert(false,"Unknown part");
