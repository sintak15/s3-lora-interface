/* Rear power-pocket fit concept, mm. Based on the photographed V4 outline.
   Separate prototype: does not replace a current shell or establish port fit.
   Assembly coordinates: +Y toward antenna/switch, +Z front to rear.
   User reference: power assembly 70 x 30 x 15; main body 32 overall.
   Front mounts, final board retention and panel cutouts await physical fit.
*/
part = "assembled"; // [assembled,rear,section,components]
case_w = 104;
case_l = 124;
body_depth = 32; // overall front-to-rear depth away from pocket
front_depth = 16; // existing V4 seam datum, verify against printed face
wall = 2.4;
skin = 2.4;
corner_r = 7;
power_size = [70,30,15];
power_xy = [(case_w-power_size[0])/2,78];
board_clearance = 1;
retention_allowance = 1.5;
foot_height = 1;
foot_y = 4;
foot_l = 8;
eps = 0.04;
$fn = $preview ? 32 : 64;

pocket_xy = [power_xy[0]-board_clearance-wall,
             power_xy[1]-board_clearance-wall];
pocket_size = [power_size[0]+2*(board_clearance+wall),
               power_size[1]+2*(board_clearance+wall)];
pocket_extra = power_size[2]+board_clearance+retention_allowance;
maximum_depth = body_depth+pocket_extra;
power_z = body_depth-skin+retention_allowance;
case_pts = [[5,5],[case_w-5,5],[5,case_l-5],[case_w-5,case_l-5]];
// Desk touches the downhill pocket edge and the lower foot edge.
stand_run = pocket_xy[1]-foot_y;
stand_angle = atan((pocket_extra-foot_height)/stand_run);
assert(body_depth>front_depth+skin+4,"Insufficient rear shell depth");
assert(pocket_xy[0]>wall && pocket_xy[1]>wall &&
       pocket_xy[0]+pocket_size[0]<case_w-wall &&
       pocket_xy[1]+pocket_size[1]<case_l-wall,"Pocket exceeds case");
echo(body_mm=[case_w,case_l,body_depth],power_mm=power_size,
     maximum_depth_mm=maximum_depth,desk_tilt_degrees=stand_angle,
     pocket_outer_mm=pocket_size);

module rounded(w,l,h,r=3) {
 hull() for(x=[r,w-r],y=[r,l-r]) translate([x,y,0]) cylinder(r=r,h=h);
}
module pocket_outline(inset=0,h=1) {
 translate([pocket_xy[0]+inset,pocket_xy[1]+inset,0])
  rounded(pocket_size[0]-2*inset,pocket_size[1]-2*inset,h,max(1,4-inset));
}
module rear_assembled() {
 difference() {
  union() {
   difference() {
    union() {
     translate([0,0,front_depth]) rounded(case_w,case_l,body_depth-front_depth,corner_r);
     translate([0,0,body_depth-eps]) pocket_outline(0,pocket_extra+eps);
    }
    // Open seam, hollow main shell and continuous opening into pocket.
    translate([wall,wall,front_depth-eps])
     rounded(case_w-2*wall,case_l-2*wall,body_depth-skin-front_depth+eps,corner_r-wall);
    translate([0,0,body_depth-skin-eps])
     pocket_outline(wall,pocket_extra+eps);
   }
   // Blind corner pilots for screws entering through existing front face.
   for(p=case_pts) translate([p[0],p[1],front_depth])
    cylinder(d=8,h=body_depth-skin-front_depth+eps);
   // Full-width pocket rim is one desk contact; two feet establish the other.
   for(x=[12,case_w-24]) translate([x,foot_y,body_depth-eps])
    rounded(12,foot_l,foot_height+eps,2);
  }
  for(p=case_pts) translate([p[0],p[1],front_depth-eps])
   cylinder(d=2.6,h=body_depth-skin-front_depth-1+eps);
 }
}
module power_ghost() {
 color([0.12,0.55,0.28,0.75]) translate([power_xy[0],power_xy[1],power_z]) cube(power_size);
}
module front_reference() {
 // Reference silhouette only: no assumed screen or internal mounting geometry.
 color([0.20,0.25,0.31,0.30]) rounded(case_w,case_l,front_depth,corner_r);
}
if(part=="rear") {
 // Planar seam on bed. Raised outer pocket prints upward; ceiling needs support.
 translate([0,0,-front_depth]) rear_assembled();
} else if(part=="section") {
 intersection() {
  union() { rear_assembled(); front_reference(); }
  translate([case_w/2,-eps,-eps]) cube([case_w,case_l+2*eps,maximum_depth+2*eps]);
 }
 if($preview) power_ghost();
} else if(part=="components") power_ghost();
else if(part=="assembled") {
 color([0.37,0.45,0.54,0.8]) rear_assembled();
 if($preview) { front_reference(); power_ghost(); }
} else assert(false,"Unknown part");
