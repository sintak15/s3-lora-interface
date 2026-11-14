/* V6 slim handheld prototype, millimetres.
   CYD front only; screenless Heltec internal; single measured 18650 holder;
   photo-sized 25 x 20 USB-C power board (rotated); ATGM336H, ADS1115 and oval speaker.
   No outside/light/5V-monitor sensors. See docs/ENCLOSURE_V6_SLIM.md.
   Mounts are provisional: measure boards, solder tails, plugs and antenna.
   rear() prints floor-down; assembled view reflects it into assembly space.
   Component ghosts are preview only and never included in exported STL.
*/

/* [Output] */
part = "exploded"; // [front,rear,print_layout,assembled,exploded,components,fit_coupon,patch_retainer,heltec_brackets]
show_components = true;
show_screen_preview = true; // preview-only dark glass, never enters STL
explosion = 38;

// Y=0 is TOP (far edge in front preview); Y=case_l is the lower grip end.
/* [Shell] */
case_w = 112;
case_l = 108;
case_d = 32;
wall = 2.2;
skin = 2.2;
radius = 9;
front_depth = 14;
lip_height = 1.6;
lip_thickness = 1.1;
lip_gap = 0.3;
fit_gap = 0.5;

/* [Screen board - previous measured dimensions] */
cyd_size = [86,50,9.5]; // physical board rotated 90 degrees: USB faces right
cyd_xy = [(case_w-86)/2-0.18,6]; // centres measured glass, not just PCB
cyd_face_gap = 0.3;
cyd_pcb_from_glass = 5.9;
cyd_hole_inset = [4,4];
cyd_hole_pitch = [78,42];
cyd_pilot = 1.8; // M2 self-tapping pilot; trial-fit printed coupon
window_size = [67.2,48]; // 1 mm overlap on each edge of 50 x 69.2 glass
window_xy = [(case_w-window_size[0])/2,cyd_xy[1]+1];
cyd_usb_width = 16;
cyd_usb_height = 10;
cyd_usb_center_y = cyd_xy[1]+25;
cyd_usb_center_z = 11; // from exterior front; verify actual connector
sd_access = false; // keep shell clean; remove rear for SD by default
sd_y = 61; // optional left wall slot: VERIFY connector position

/* [Rear-mounted hardware] */
holder_size = [76.4,22.6,20.9]; // user confirmed, single 18650 including holder
holder_xy = [18,77.4];
holder_seat = 2.4;
heltec_size = [25.7,52,10]; // provisional FULL height incl. remaining four pins
heltec_xy = [38,22];
heltec_seat = 2;
heltec_bar_ys = [24,40]; // offsets from PCB end; move away from the four wired pads
heltec_pcb_t = 1.6; // measure clear edge contact height above support plane
heltec_bar_t = 2.4;
heltec_bar_w = 6;
heltec_edge_pad = 0.7; // contact ONLY clear PCB margins
heltec_top_gap = 0.6; // crossbar bridge clears complete component/pin envelope
power_size = [25,20,8]; // photo confirms PCB X/Y only; height MUST be measured
power_xy = [case_w-wall-power_size[0],48];
power_seat = 2;
power_usb_center_y = 58; // right-facing USB-C; VERIFY connector offset
power_usb_from_pcb = 2.6; // connector centre above PCB underside, VERIFY
power_usb_opening = [13,8]; // cable boot clearance along Y/Z
speaker_enabled = true;
speaker_size = [40.8,28.2,10.3];
speaker_xy = [68,10.8];
speaker_seat = 2.4; // acoustic space to rear grille

/* [Front side compartment - provisional module dimensions] */
gps_size = [18,18,8];
gps_xy = [45,58];
gps_seat = 2;
patch_size = [18,18,7.6]; // includes carrier; ceramic faces front (-Z)
patch_xy = [14,58];
patch_seat = 3; // air gap below ceramic; not the carrier support height
patch_carrier_t = 1.6; // measure
patch_edge = 0.8; // requires a clear carrier border at least this wide
ads_size = [28,18,10]; // PCB rotated to fit lower module row
ads_xy = [75,58];
ads_seat = 2;

/* [Panel hardware - K-pad momentary power button and SMA] */
sma_d = 6.5;
sma_x = 48;
sma_z = 23;
button_hole_d = 12.4; // supplied button: 12mm mounting barrel + print clearance
button_body_depth = 23; // supplied flange underside to terminal ends
button_wire_space = 5;
button_keepout_d = 16; // 14.3mm visible flange; allow provisional nut clearance
switch_y = 42; // left wall, clear of Heltec and lower grip
switch_z = 21;

/* [Fasteners and straps] */
case_pilot = 2.6; // M3 self-tapping; no heat-set insert assumed
case_clearance = 3.4;
boss_d = 8;
strap_width = 3.4;
strap_height = 1.6;

/* [Hidden] */
$fn = $preview ? 32 : 64;
eps = 0.04;
rear_depth = case_d-front_depth;
cyd_face_z = skin+cyd_face_gap;
cyd_pcb_z = cyd_face_z+cyd_pcb_from_glass;
corners = [[6,6],[case_w-6,6],[6,case_l-6],[case_w-6,case_l-6]];

// A component box is [x,y,z,w,l,h] in the ASSEMBLED frame.
function front_box(xy,size,seat) = [xy[0],xy[1],skin+seat,size[0],size[1],size[2]];
function rear_box(xy,size,seat) = [xy[0],xy[1],case_d-skin-seat-size[2],size[0],size[1],size[2]];
front_boxes = [front_box(cyd_xy,cyd_size,cyd_face_gap),
              front_box(gps_xy,gps_size,gps_seat),
              front_box(patch_xy,patch_size,patch_seat),
              front_box(ads_xy,ads_size,ads_seat)];
rear_boxes = concat([rear_box(holder_xy,holder_size,holder_seat),
                    rear_box(heltec_xy,heltec_size,heltec_seat),
                    rear_box(power_xy,power_size,power_seat)],
                   speaker_enabled ? [rear_box(speaker_xy,speaker_size,speaker_seat)] : []);
function overlap(a,b) = a[0]<b[0]+b[3] && b[0]<a[0]+a[3] &&
                        a[1]<b[1]+b[4] && b[1]<a[1]+a[4] &&
                        a[2]<b[2]+b[5] && b[2]<a[2]+a[5];
panel_boxes = [[wall,switch_y-button_keepout_d/2,switch_z-button_keepout_d/2,
                button_body_depth+button_wire_space,button_keepout_d,button_keepout_d],
               [sma_x-6,wall,sma_z-6,12,9,12]]; // connector/switch body keepouts
all_boxes = concat(front_boxes,rear_boxes,panel_boxes);
// Crossbar/post envelope intentionally contains the Heltec, but must clear panels.
for(dy=heltec_bar_ys,p=panel_boxes)
 assert(!overlap([heltec_xy[0]-5,heltec_xy[1]+dy-heltec_bar_w/2,
                  case_d-skin-heltec_seat-heltec_size[2]-heltec_top_gap-heltec_bar_t,
                  heltec_size[0]+9.5,heltec_bar_w,
                  heltec_size[2]+heltec_top_gap+heltec_bar_t],p),
        "Heltec bracket/post conflicts with panel hardware; move heltec_bar_ys");
assert(case_d>=32,"Default flat Heltec, brackets and wiring clearance require 32mm");
assert(heltec_size[2]>=4,"Measure COMPLETE Heltec including four pins and solder");
for(i=[0:len(all_boxes)-1]) {
 b=all_boxes[i];
 assert(b[0]>=wall && b[1]>=wall && b[0]+b[3]<=case_w-wall+eps && b[1]+b[4]<=case_l-wall,
        str("Component exceeds shell footprint: ",i));
 assert(b[2]>skin && b[2]+b[5]<case_d-skin,str("Component exceeds shell depth: ",i));
 for(j=[0:len(all_boxes)-1]) if(j>i)
  assert(!overlap(b,all_boxes[j]),str("Component envelopes overlap: ",i," / ",j));
}
echo(case_mm=[case_w,case_l,case_d],holder_mm=holder_size,
     provisional_power_mm=power_size,provisional_heltec_mm=heltec_size,
     grip_height_mm=case_l-window_xy[1]-window_size[1]);

module rounded(w,l,h,r) {
 hull() for(x=[r,w-r],y=[r,l-r]) translate([x,y,0]) cylinder(r=r,h=h);
}
module shell(depth) {
 difference() {
  rounded(case_w,case_l,depth,radius);
  translate([wall,wall,skin]) rounded(case_w-2*wall,case_l-2*wall,depth+eps,max(1,radius-wall));
 }
}
module lip() {
 inset=wall+lip_gap;
 // Collar ties the inset lip to the shell; a gap alone would leave floating parts.
 difference() {
  translate([wall-0.2,wall-0.2,rear_depth-1.2])
   rounded(case_w-2*(wall-0.2),case_l-2*(wall-0.2),1.2,max(1,radius-wall+0.2));
  translate([inset+lip_thickness,inset+lip_thickness,rear_depth-1.2-eps])
   rounded(case_w-2*(inset+lip_thickness),case_l-2*(inset+lip_thickness),1.2+2*eps,
           max(1,radius-inset-lip_thickness));
 }

 difference() {
  translate([inset,inset,rear_depth-eps])
   rounded(case_w-2*inset,case_l-2*inset,lip_height+eps,max(1,radius-inset));
  translate([inset+lip_thickness,inset+lip_thickness,rear_depth-2*eps])
   rounded(case_w-2*(inset+lip_thickness),case_l-2*(inset+lip_thickness),lip_height+3*eps,
           max(1,radius-inset-lip_thickness));
  // Front screw pillars occupy these corners: interrupt lip to avoid collision.
  for(p=corners) translate([p[0],p[1],rear_depth-2*eps]) cylinder(d=boss_d+2*lip_gap,h=lip_height+4*eps);
 }
}
module screw_bosses(depth,pilot=false) {
 for(p=corners) translate([p[0],p[1],skin-eps]) difference() {
  cylinder(d=boss_d,h=depth-skin+eps);
  translate([0,0,pilot ? 0.8 : -skin]) cylinder(d=pilot ? case_pilot : case_clearance,h=depth+eps);
 }
}
// Narrow corner seats, low edge guides, two raised tie bridges. No assumed PCB holes.
// Thread ties through horizontal tunnels below PCB, then over clear PCB margins.
module cradle(xy,size,seat=2,ties=1,guides=true) {
 z=skin+seat;
 for(x=[xy[0],xy[0]+size[0]-2.5],y=[xy[1],xy[1]+size[1]-2.5])
  translate([x,y,skin-eps]) cube([2.5,2.5,seat+eps]);
 if(guides) for(x=[xy[0]-fit_gap-1.1,xy[0]+size[0]+fit_gap])
  translate([x,xy[1]+size[1]/2-3,skin-eps]) cube([1.1,6,seat+1.5+eps]);
 if(ties>0) for(k=[1:ties]) {
  y=xy[1]+size[1]*k/(ties+1);
  difference() {
   translate([xy[0]+2,y-strap_width/2-1,skin-eps]) cube([size[0]-4,strap_width+2,seat+eps]);
   translate([xy[0]+1,y-strap_width/2,skin+0.3]) cube([size[0]-2,strap_width,strap_height]);
  }
 }
}
// Flat PCB seat and blind M2 posts: no full headers and no OLED positioning.
// Holder is horizontal; rotate its cradle so straps still cross the short axis.
module holder_mounts() {
 translate([holder_xy[0]+holder_size[0],holder_xy[1],0]) rotate([0,0,90])
  cradle([0,0],[holder_size[1],holder_size[0],holder_size[2]],holder_seat,2);
}
module heltec_mounts() {
 cradle(heltec_xy,heltec_size,heltec_seat,0);
 for(dy=heltec_bar_ys,x=[heltec_xy[0]-3,heltec_xy[0]+heltec_size[0]+2.5])
  translate([x,heltec_xy[1]+dy,skin-eps]) difference() {
   cylinder(d=4,h=heltec_seat+heltec_size[2]+heltec_top_gap+eps);
   translate([0,0,0.8]) cylinder(d=1.6,h=heltec_seat+heltec_size[2]+heltec_top_gap+1);
  }
}
// Print bar face down, edge-contact feet upward. M2 clearance holes at both ends.
module heltec_bar() {
 foot_h=heltec_size[2]+heltec_top_gap-heltec_pcb_t;
 difference() {
  union() {
   translate([-5,-heltec_bar_w/2,0]) cube([heltec_size[0]+9.5,heltec_bar_w,heltec_bar_t]);
   for(x=[0,heltec_size[0]-heltec_edge_pad])
    translate([x,-heltec_bar_w/2,heltec_bar_t-eps]) cube([heltec_edge_pad,heltec_bar_w,foot_h+eps]);
  }
  for(x=[-3,heltec_size[0]+2.5]) translate([x,0,-eps]) cylinder(d=2.2,h=heltec_bar_t+2*eps);
 }
}
module heltec_bars_in_rear() {
 for(dy=heltec_bar_ys)
  translate([heltec_xy[0],heltec_xy[1]+dy,skin+heltec_seat+heltec_size[2]+heltec_top_gap+heltec_bar_t])
   mirror([0,0,1]) heltec_bar();
}
module cyd_mounts() {
 for(ix=[0,1],iy=[0,1])
  translate([cyd_xy[0]+cyd_hole_inset[0]+ix*cyd_hole_pitch[0],
             cyd_xy[1]+cyd_hole_inset[1]+iy*cyd_hole_pitch[1],skin-eps])
   difference() {
    cylinder(d=5.6,h=cyd_pcb_z-skin+eps);
    translate([0,0,0.8]) cylinder(d=cyd_pilot,h=cyd_pcb_z);
   }
}
// Supports reach the carrier underside, leaving the centre/ceramic unobstructed.
// Actual carrier must provide a clear border >= patch_edge; otherwise redesign.
module patch_mounts() {
 for(x=[patch_xy[0]-2,patch_xy[0]+patch_size[0]+2],
     y=[patch_xy[1]+3,patch_xy[1]+patch_size[1]-3])
  translate([x,y,skin-eps]) difference() {
   cylinder(d=4,h=patch_seat+patch_size[2]+0.3+eps);
   translate([0,0,0.8]) cylinder(d=1.6,h=patch_seat+patch_size[2]+1);
  }
 top=skin+patch_seat+patch_size[2]-patch_carrier_t;
 for(x=[patch_xy[0],patch_xy[0]+patch_size[0]-patch_edge],
     y=[patch_xy[1],patch_xy[1]+patch_size[1]-2])
  translate([x,y,skin-eps]) cube([patch_edge,2,top-skin+eps]);
 for(x=[patch_xy[0]-fit_gap-1.1,patch_xy[0]+patch_size[0]+fit_gap])
  translate([x,patch_xy[1]+patch_size[1]/2-3,skin-eps])
   cube([1.1,6,top-skin+patch_carrier_t+1]);
}
// Frame behind the carrier; open centre, 0.3mm nominal gap prevents ceramic loading.
module patch_retainer() {
 difference() {
  translate([-4,0,0]) cube([patch_size[0]+8,patch_size[1],1.6]);
  translate([patch_edge,patch_edge,-eps])
   cube([patch_size[0]-2*patch_edge,patch_size[1]-2*patch_edge,1.6+2*eps]);
  for(x=[-2,patch_size[0]+2],y=[3,patch_size[1]-3])
   translate([x,y,-eps]) cylinder(d=2.2,h=1.6+2*eps);
 }
}
module front() {
 difference() {
  union() {
   shell(front_depth);
   screw_bosses(front_depth,true);
   cyd_mounts();
   cradle(gps_xy,gps_size,gps_seat);
   patch_mounts(); // no transverse strap bridge beneath the ceramic
   cradle(ads_xy,ads_size,ads_seat);
  }
  translate([window_xy[0],window_xy[1],-eps])
   rounded(window_size[0],window_size[1],skin+2*eps,2);
  // Landscape board USB faces right; opening crosses the shell seam.
  translate([case_w-wall-eps,cyd_usb_center_y-cyd_usb_width/2,cyd_usb_center_z-cyd_usb_height/2])
   cube([wall+2*eps,cyd_usb_width,cyd_usb_height]);
  if(sd_access) translate([-eps,sd_y,5]) cube([wall+2*eps,20,5]);
 }
}
module rear() {
 power_usb_z=skin+power_seat+power_usb_from_pcb;
 difference() {
  union() {
   shell(rear_depth);
   lip();
   screw_bosses(rear_depth);
   holder_mounts();
   heltec_mounts();
   // No guide along the connector-facing wall; USB must reach the opening.
   cradle(power_xy,power_size,power_seat,1,false);
   if(speaker_enabled) cradle(speaker_xy,speaker_size,speaker_seat,2);
  }
  for(p=corners) translate([p[0],p[1],-eps]) cylinder(d=case_clearance,h=rear_depth+2*eps);
  // CYD cable-boot opening crosses the seam; matching notch in both halves.
  translate([case_w-wall-eps,cyd_usb_center_y-cyd_usb_width/2,case_d-cyd_usb_center_z-cyd_usb_height/2])
   cube([wall+2*eps,cyd_usb_width,cyd_usb_height]);
  translate([case_w-wall-eps,power_usb_center_y-power_usb_opening[0]/2,power_usb_z-power_usb_opening[1]/2])
   cube([wall+2*eps,power_usb_opening[0],power_usb_opening[1]]);
  translate([sma_x,-eps,case_d-sma_z]) rotate([-90,0,0]) cylinder(d=sma_d,h=wall+2*eps);
  translate([-eps,switch_y,case_d-switch_z]) rotate([0,90,0])
   cylinder(d=button_hole_d,h=wall+2*eps);
  if(speaker_enabled) for(x=[speaker_xy[0]+8:4:speaker_xy[0]+speaker_size[0]-7])
   translate([x,speaker_xy[1]+6,-eps]) rounded(1.6,speaker_size[1]-12,skin+2*eps,0.8);
 }
}
module ghosts(gap=0) {
 colors=[[0.08,0.5,0.7,0.7],[0.2,0.7,0.3,0.75],[0.85,0.7,0.4,0.8],[0.2,0.3,0.85,0.75],
         [0.8,0.25,0.15,0.8],[0.15,0.2,0.3,0.8],[0.35,0.35,0.4,0.8],[0.2,0.2,0.2,0.8]];
 for(i=[0:len(all_boxes)-1]) let(b=all_boxes[i]) color(colors[i % len(colors)])
  translate([b[0],b[1],b[2]+(i>=len(front_boxes) ? gap : 0)]) cube([b[3],b[4],b[5]]);
}
module assembly(gap=0) {
 color([0.22,0.29,0.36]) front();
 if($preview && show_screen_preview)
  color([0.015,0.035,0.055]) translate([window_xy[0]-1,window_xy[1]-1,skin+0.1])
   cube([window_size[0]+2,window_size[1]+2,0.15]);
 translate([patch_xy[0],patch_xy[1],skin+patch_seat+patch_size[2]+0.3])
  color([0.3,0.35,0.4]) patch_retainer();
 translate([0,0,case_d+gap]) mirror([0,0,1]) color([0.35,0.42,0.5,0.65]) rear();
 translate([0,0,case_d+gap]) mirror([0,0,1]) color([0.2,0.25,0.3]) heltec_bars_in_rear();
 if($preview && show_components) ghosts(gap);
}
module coupon() {
 difference() {
  rounded(60,32,3,3);
  for(i=[0:2]) translate([8+i*10,9,-eps]) cylinder(d=[1.8,2.6,3.4][i],h=4);
  translate([39,5,-eps]) rounded(13,8,4,1);
  translate([14,24,-eps]) cylinder(d=button_hole_d,h=4);
  translate([32,25,-eps]) cylinder(d=sma_d,h=4);
 }
 translate([62,0,0]) cube([29,24,skin]);
 cradle([64,2],[25,20,8],2,1,false);
}
// A 0.02mm separation excludes the intentional coincident seam plane.
if(part=="interference") intersection() { front(); translate([0,0,case_d+0.02]) mirror([0,0,1]) rear(); }
else if(part=="front") front();
else if(part=="rear") rear();
else if(part=="assembled") assembly();
else if(part=="exploded") assembly(explosion);
else if(part=="components") ghosts();
else if(part=="fit_coupon") coupon();
else if(part=="heltec_brackets") for(i=[0:1]) translate([5,heltec_bar_w/2+i*(heltec_bar_w+5),0]) heltec_bar();
else if(part=="patch_retainer") translate([4,0,0]) patch_retainer();
else if(part=="print_layout") { front(); translate([case_w+10,0,0]) rear(); }
else assert(false,"Unknown part");
