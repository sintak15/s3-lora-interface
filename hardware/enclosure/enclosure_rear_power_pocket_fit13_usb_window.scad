/* Two-piece, low-support rear prototype. Millimetres.
   +Y is antenna/switch end. Main body 32; maximum assembled depth 51.5.
   fit13: USB window enclosed by 3 mm upper / 5 mm lower wall bands; 8 mm ledges retained.
   Flat exterior faces on bed. Ports and board retention remain pending fit.
*/
part = "cup"; // [layout,shell,cup,assembled,interference]
$fn = 64;
eps = 0.04;
case_w = 104;
case_l = 124;
body_depth = 32;
front_depth = 16;
wall = 2.4;
skin = 2.4;
power_size = [70,30,15];
power_xy = [17,78];
pocket_xy = [13.6,74.6];
pocket_size = [76.8,36.8];
pocket_extra = 19.5; // +2 mm height for switch-to-PCB clearance
max_depth = body_depth+pocket_extra;
locator_depth = 3;
locator_inset = 0.9;
fit = 0.3; // per side, verify with material/printer
boss_d = 7;
pilot_d = 1.6; // provisional M2 self-tapping pilot
clearance_d = 2.3;
case_pts = [[5,5],[99,5],[5,119],[99,119]];
cup_pts = [for(x=[pocket_xy[0]+8,pocket_xy[0]+pocket_size[0]-8],
               y=[pocket_xy[1]-3,pocket_xy[1]+pocket_size[1]+3]) [x,y]];

module rounded(w,l,h,r) {
 hull() for(x=[r,w-r],y=[r,l-r]) translate([x,y,0]) cylinder(r=r,h=h);
}
module outline(inset,h) {
 translate([pocket_xy[0]+inset,pocket_xy[1]+inset,0])
  rounded(pocket_size[0]-2*inset,pocket_size[1]-2*inset,h,max(1,4-inset));
}
// Fit revision: +2 mm TOTAL on each internal plan dimension, centred.
// Original main plate and four screw centres are deliberately unchanged.
// No collar: a larger cavity cannot retain the original collar wall thickness.
fit_growth = 2;
charger_notch_width = 18; // along long wall; photo-based, verify cable boot
charger_fill_top = 3; // wall at mating rim, as marked in the reference
charger_fill_bottom = 5; // wall above the interior floor
charger_window_height = max_depth-1.6-body_depth-charger_fill_top-charger_fill_bottom;
assert(charger_window_height > 0, "USB window must remain open");
charger_from_outside_end = 15; // user measurement from exterior short wall
charger_center_x = pocket_xy[0]+pocket_size[0]+fit_growth/2-charger_from_outside_end;
// Switch body 14 x 8.55; 0.15 mm fitting allowance per side.
switch_notch_width = 14.3;
switch_notch_depth = 8.85;
switch_center_y = 102; // low-X short wall, toward the +Y long-wall corner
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
  for(p=cup_pts) translate([p[0],p[1],body_depth-skin-2*eps]) cylinder(d=10,h=1+4*eps);
 }
}
module shell_assembled() {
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
  // Cup collar enters aperture with 0.3 mm clearance per side.
  translate([0,0,body_depth-skin-eps]) outline(locator_inset-fit,skin+2*eps);
  for(p=cup_pts) translate([p[0],p[1],body_depth-skin-eps])
   cylinder(d=clearance_d,h=skin+2*eps);
  for(p=case_pts) translate([p[0],p[1],front_depth-eps])
   cylinder(d=2.6,h=body_depth-skin-front_depth-1+eps);
 }
}
// Opening moved to high-X end of same -Y wall; omit its cable-side post.
active_cup_pts = [for(p=cup_pts)
 if(!(p[0]>case_w/2 && p[1]<power_xy[1])) p];
assert(len(active_cup_pts)==3,"Three mounting posts required");
// Enclosed rectangular window; preserve its existing width and wall position.
module charger_opening() {
 translate([charger_center_x-charger_notch_width/2,
            pocket_xy[1]-fit_growth/2-eps,body_depth+charger_fill_top])
  cube([charger_notch_width,wall+2*eps,charger_window_height]);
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
     translate([p[0],p[1]<power_xy[1] ? pocket_xy[1] : pocket_xy[1]+pocket_size[1],body_depth])
      cylinder(d=3,h=pocket_extra);
    }
   }
  }
  translate([0,0,body_depth-locator_depth-eps])
   enlarged_outline(wall,pocket_extra+locator_depth-skin+eps);
  // Roof 1.6 mm inside the original 2.4 mm perimeter wall.
  translate([0,0,max_depth-skin-eps]) enlarged_outline(wall,0.8+2*eps);
  charger_opening();
  // U-shaped switch slot, open at mating rim on the low-X short wall.
  translate([pocket_xy[0]-fit_growth/2-eps,
             switch_center_y-switch_notch_width/2,body_depth-eps])
   cube([wall+2*eps,switch_notch_width,switch_notch_depth+eps]);
  for(p=active_cup_pts) {
   translate([p[0],p[1],body_depth-eps]) cylinder(d=pilot_d,h=8+eps);
   // Open relief on print-bed side; tapered end closes without a flat ceiling.
   // Retain the complete original 8 mm screw pilot and 0.4 mm separation.
   translate([p[0],p[1],body_depth+8.4]) cylinder(d1=0,d2=4,h=2);
   translate([p[0],p[1],body_depth+10.4-eps]) cylinder(d=4,h=pocket_extra-10.4+2*eps);
  }
 }
}
// PCB end supports: 5 mm above interior floor, 8 mm into the cavity.
ledge_height = 5;
ledge_width = 8;
interior_floor_z = max_depth-1.6;
inner_x = pocket_xy[0]-fit_growth/2+wall;
inner_y = pocket_xy[1]-fit_growth/2+wall;
inner_w = pocket_size[0]+fit_growth-2*wall;
inner_l = pocket_size[1]+fit_growth-2*wall;
module cup_assembled() {
 difference() {
 union() {
  cup_without_ledges();
  // Small overlaps join each ledge to floor, end wall and both long walls.
  for(x=[inner_x-eps,inner_x+inner_w-ledge_width])
   translate([x,inner_y-eps,interior_floor_z-ledge_height])
    cube([ledge_width+eps,inner_l+2*eps,ledge_height+eps]);
 }
 // Keep the complete USB window clear through the ledge/wall overlap.
 charger_opening();
 }
}
module shell_print() {
 translate([0,0,body_depth]) mirror([0,0,1]) shell_assembled();
}
module cup_print() {
 translate([-pocket_xy[0],-pocket_xy[1]+6.5,max_depth]) mirror([0,0,1]) cup_assembled();
}
echo(body_depth_mm=body_depth,max_assembled_depth_mm=max_depth,
     power_mm=power_size,parts="shell and cup; exterior flat faces on bed",
     internal_cavity_mm=[74,34],collar="removed for backplate compatibility",
     charger_window_mm=[charger_notch_width,charger_window_height],
     charger_fill_bands_mm=[charger_fill_top,charger_fill_bottom]);
if(part=="shell") shell_print();
else if(part=="cup") cup_print();
else if(part=="layout") { shell_print(); translate([case_w+10,0,0]) cup_print(); }
// Separate intentional mating planes for a volumetric interference check.
else if(part=="interference") intersection() { shell_assembled(); translate([0,0,0.02]) cup_assembled(); }
else if(part=="assembled") {
 color([0.38,0.46,0.55]) shell_assembled();
 color([0.23,0.31,0.40]) cup_assembled();
 if($preview) color([0.1,0.7,0.25,0.55])
  translate([power_xy[0],power_xy[1],body_depth-skin+1.5]) cube(power_size);
} else assert(false,"Unknown part");
