#include <Arduino.h>

// If you want to use a set of functions to handle SD/SPIFFS/HTTP,
//  please include <SD.h>,<SPIFFS.h>,<HTTPClient.h> before <M5GFX.h>
// #include <SD.h>
// #include <SPIFFS.h>
// #include <HTTPClient.h>

// #include "netherlands_psv.football-logos.cc.h"
#include "netherlands_eredivisie.football-logos.cc.h"

#include "netherlands_ado-den-haag.football-logos.cc.h"
#include "netherlands_ajax.football-logos.cc.h"
#include "netherlands_az-alkmaar.football-logos.cc.h"
#include "netherlands_excelsior-rotterdam.football-logos.cc.h"
#include "netherlands_fc-groningen.football-logos.cc.h"
#include "netherlands_fc-utrecht.football-logos.cc.h"
#include "netherlands_feyenoord.football-logos.cc.h"
#include "netherlands_fortuna-sittard.football-logos.cc.h"
#include "netherlands_go-ahead-eagles.football-logos.cc.h"
#include "netherlands_nec-nijmegen.football-logos.cc.h"
#include "netherlands_pec-zwolle.football-logos.cc.h"
#include "netherlands_psv.football-logos.cc.h"
#include "netherlands_sc-cambuur.football-logos.cc.h"
#include "netherlands_sc-heerenveen.football-logos.cc.h"
#include "netherlands_sparta-rotterdam.football-logos.cc.h"
#include "netherlands_telstar.football-logos.cc.h"
#include "netherlands_twente.football-logos.cc.h"
#include "netherlands_willem-ii.football-logos.cc.h"

#include <stdint.h>

#include <M5GFX.h>
M5GFX display;

static float zoom, zoomv;

static uint8_t nul;

float offY;
float dw;
float dh;

float scale;

uint8_t bckColor;

class Club {
public:
  String name;
  int num;
  const uint8_t* pPng;
  int width;
  int height;
  float zoomh;
  float zoomv;

  Club(String name, int num, const uint8_t* pPng, int width, int height)
    : name(name), num(num), pPng(pPng), width(width), height(height) {
    zoomh = (float)width / display.width();
    zoomv = (float)height / display.height();
  }


  void setZoom() {
    zoomh = (float)width / display.width();
    zoomv = (float)height / display.height();
  }

  void serialPrint() {
    Serial.print(String(name));
    Serial.print(String(" "));
    Serial.print(num);
    Serial.print(String(" w="));
    Serial.print(width);
    Serial.print(String(" h="));
    Serial.print(height);
    Serial.print(String(" zoomh="));
    Serial.print(zoomh);
    Serial.print(String(" zoomv="));
    Serial.print(zoomv);
    Serial.println();
  }
private:
};

void setZoom() {
  zoom = (float)(display.width()) / display.width();
  zoomv = (float)(display.height()) / display.height();
}



// const uint8_t* pointer = netherlands_psv_football_logos_cc_data;

unsigned long drawClubZoomIn(Club* club) {
  unsigned long start = micros();
  // display.clear(TFT_RED);
  int step = display.isEPD() ? 10 : 2;
  for (int i = 20; i < 99; i += step) {
    float scale = 0.1 + (float)i / 50;
    // display.drawPng(club->pPng, ~0u,
    //                 ((dw - (scale * dw)) / 2),                           // x: X coordinate of drawing start point
    //                 (dh - (scale * dh)) / 2,                             // y: Y coordinate of drawing start point
    //                 (float)(scale * dw * zoom),                          // maxWidth: Maximum image width
    //                 (float)(scale * dh * zoomv),                         // maxHeight: Maximum image height
    //                 0,                                                   // offX: X axis offset
    //                 0,                                                   // offY: Y axis offset
    //                 (float)zoom * (1 / max(club->zoomh, club->zoomv)),   // scale_x: X direction scaling ratio
    //                 (float)zoomv * (1 / max(club->zoomh, club->zoomv)),  // scale_y: Y direction scaling ratio
    //                 datum_t::middle_center                               // datum: Image alignment, default is top left
    // );
    display.drawPng(club->pPng, ~0u,
                    0,                        // x: X coordinate of drawing start point
                    0,                        // y: Y coordinate of drawing start point
                    display.width(),          // maxWidth: Maximum image width
                    display.height(),         // maxHeight: Maximum image height
                    0,                        // offX: X axis offset
                    0,                        // offY: Y axis offset
                    scale,                    // offY: Y axis offset
                    scale,                    // scale_y: Y direction scaling ratio
                    datum_t::middle_center);  // datum: Image alignment, default is top left
    // display.drawPng(club->pPng, ~0u,
    //                 0,                        // x: X coordinate of drawing start point
    //                 0,                        // y: Y coordinate of drawing start point
    //                 display.width(),          // maxWidth: Maximum image width
    //                 display.height(),         // maxHeight: Maximum image height
    //                 0,                        // offX: X axis offset
    //                 0,                        // offY: Y axis offset
    //                 scale,                    // offY: Y axis offset
    //                 scale,                    // scale_y: Y direction scaling ratio
    //                 datum_t::middle_center);  // datum: Image alignment, default is top left
  }
  return micros() - start;
}

unsigned long drawClubZoomOut(Club* club) {
  unsigned long start = micros();
  // display.clear(TFT_RED);
  int leftPrev, rightPrev, topPrev, bottomPrev = 0;
  int step = display.isEPD() ? 10 : 2;
  Serial.println();
  Serial.print(club->name);
  for (int i = 100; i > 20; i -= step) {
    float scale = 0.1 + (float)i / 50;
    Serial.print(" i=" + String(i) + ", scale=" + String(scale));
    display.drawPng(club->pPng, ~0u,
                    0,                        // x: X coordinate of drawing start point
                    0,                        // y: Y coordinate of drawing start point
                    display.width(),          // maxWidth: Maximum image width
                    display.height(),         // maxHeight: Maximum image height
                    0,                        // offX: X axis offset
                    0,                        // offY: Y axis offset
                    scale,                    // scale_x: X direction scaling ratio
                    scale,                    // scale_y: Y direction scaling ratio
                    datum_t::middle_center);  // datum: Image alignment, default is top left
    int left = (int)((display.width() - (club->width * scale)) / 2);
    for (int j = leftPrev; j <= left && left >= 0; j++) {
      display.drawFastVLine(j,                 // x: x coordinate of the starting point
                            0,                 // y: y coordinate of the starting point
                            display.height(),  // w: Line length
                            TFT_RED            //color: Line color
      );
    };
    int right = (int)display.width() - left;
    for (int j = right; j <= rightPrev && right <= display.width(); j++) {
      display.drawFastVLine(j,                 // x: x coordinate of the starting point
                            0,                 // y: y coordinate of the starting point
                            display.height(),  // w: Line length
                            TFT_RED            //color: Line color
      );
    };
    int top = (int)((display.height() - (club->height * scale)) / 2);
    for (int j = topPrev; j <= top && top >= 0; j++) {
      display.drawFastHLine(0,                // x: x coordinate of the starting point
                            j,                // y: y coordinate of the starting point
                            display.width(),  // w: Line length
                            TFT_RED           //color: Line color
      );
    };
    int bottom = (int)display.height() - top;
    for (int j = bottom; j <= bottomPrev && bottomPrev <= display.height(); j++) {
      display.drawFastHLine(0,                // x: x coordinate of the starting point
                            j,                // y: y coordinate of the starting point
                            display.width(),  // w: Line length
                            TFT_RED           //color: Line color
      );
    };
    leftPrev = left;
    rightPrev = right;
    topPrev = top;
    bottomPrev = bottom;
  }
  delay(500);
  return micros() - start;
};

unsigned long drawClub(Club* club) {
  unsigned long start = micros();
  display.drawPng(club->pPng, ~0u,
                  ((dw - (scale * dw)) / 2),                           // x: X coordinate of drawing start point
                  (dh - (scale * dh)) / 2,                             // y: Y coordinate of drawing start point
                  (float)(scale * dw * zoom),                          // maxWidth: Maximum image width
                  (float)(scale * dh * zoomv),                         // maxHeight: Maximum image height
                  0,                                                   // offX: X axis offset
                  0,                                                   // offY: Y axis offset
                  (float)zoom * (1 / max(club->zoomh, club->zoomv)),   // scale_x: X direction scaling ratio
                  (float)zoomv * (1 / max(club->zoomh, club->zoomv)),  // scale_y: Y direction scaling ratio
                  datum_t::middle_center                               // datum: Image alignment, default is top left
  );

  return micros() - start;
}


Club clubList[18] = { Club("eredivisie", 0, netherlands_eredivisie_football_logos_cc_data, NETHERLANDS_EREDIVISIE_FOOTBALL_LOGOS_CC_WIDTH, NETHERLANDS_EREDIVISIE_FOOTBALL_LOGOS_CC_HEIGHT),
                      Club("ado den haag", 1, netherlands_ado_den_haag_football_logos_cc_data, NETHERLANDS_ADO_DEN_HAAG_FOOTBALL_LOGOS_CC_WIDTH, NETHERLANDS_ADO_DEN_HAAG_FOOTBALL_LOGOS_CC_HEIGHT),
                      Club("ajax", 2, netherlands_ajax_football_logos_cc_data, NETHERLANDS_AJAX_FOOTBALL_LOGOS_CC_WIDTH, NETHERLANDS_AJAX_FOOTBALL_LOGOS_CC_HEIGHT),
                      Club("az alkmaar", 3, netherlands_az_alkmaar_football_logos_cc_data, NETHERLANDS_AZ_ALKMAAR_FOOTBALL_LOGOS_CC_WIDTH, NETHERLANDS_AZ_ALKMAAR_FOOTBALL_LOGOS_CC_HEIGHT),
                      Club("excelsior r'dam", 4, netherlands_excelsior_rotterdam_football_logos_cc_data, NETHERLANDS_EXCELSIOR_ROTTERDAM_FOOTBALL_LOGOS_CC_WIDTH, NETHERLANDS_EXCELSIOR_ROTTERDAM_FOOTBALL_LOGOS_CC_HEIGHT),
                      Club("fc groningen", 5, netherlands_fc_groningen_football_logos_cc_data, NETHERLANDS_FC_GRONINGEN_FOOTBALL_LOGOS_CC_WIDTH, NETHERLANDS_FC_GRONINGEN_FOOTBALL_LOGOS_CC_HEIGHT),
                      Club("fc utrecht", 6, netherlands_fc_utrecht_football_logos_cc_data, NETHERLANDS_FC_UTRECHT_FOOTBALL_LOGOS_CC_WIDTH, NETHERLANDS_FC_UTRECHT_FOOTBALL_LOGOS_CC_HEIGHT),
                      Club("fortuna sittard", 7, netherlands_fortuna_sittard_football_logos_cc_data, NETHERLANDS_FORTUNA_SITTARD_FOOTBALL_LOGOS_CC_WIDTH, NETHERLANDS_FORTUNA_SITTARD_FOOTBALL_LOGOS_CC_HEIGHT),
                      Club("go ahead eagles", 8, netherlands_go_ahead_eagles_football_logos_cc_data, NETHERLANDS_GO_AHEAD_EAGLES_FOOTBALL_LOGOS_CC_WIDTH, NETHERLANDS_GO_AHEAD_EAGLES_FOOTBALL_LOGOS_CC_HEIGHT),
                      Club("nec nijmegen", 9, netherlands_nec_nijmegen_football_logos_cc_data, NETHERLANDS_NEC_NIJMEGEN_FOOTBALL_LOGOS_CC_WIDTH, NETHERLANDS_NEC_NIJMEGEN_FOOTBALL_LOGOS_CC_HEIGHT),
                      Club("pec zwolle", 10, netherlands_pec_zwolle_football_logos_cc_data, NETHERLANDS_PEC_ZWOLLE_FOOTBALL_LOGOS_CC_WIDTH, NETHERLANDS_PEC_ZWOLLE_FOOTBALL_LOGOS_CC_HEIGHT),
                      Club("psv", 11, netherlands_psv_football_logos_cc_data, NETHERLANDS_PSV_FOOTBALL_LOGOS_CC_WIDTH, NETHERLANDS_PSV_FOOTBALL_LOGOS_CC_HEIGHT),
                      Club("sc cambuur", 12, netherlands_sc_cambuur_football_logos_cc_data, NETHERLANDS_SC_CAMBUUR_FOOTBALL_LOGOS_CC_WIDTH, NETHERLANDS_SC_CAMBUUR_FOOTBALL_LOGOS_CC_HEIGHT),
                      Club("sc heerenveen", 13, netherlands_sc_heerenveen_football_logos_cc_data, NETHERLANDS_SC_HEERENVEEN_FOOTBALL_LOGOS_CC_WIDTH, NETHERLANDS_SC_HEERENVEEN_FOOTBALL_LOGOS_CC_HEIGHT),
                      Club("sparta r'dam", 14, netherlands_sparta_rotterdam_football_logos_cc_data, NETHERLANDS_SPARTA_ROTTERDAM_FOOTBALL_LOGOS_CC_WIDTH, NETHERLANDS_SPARTA_ROTTERDAM_FOOTBALL_LOGOS_CC_HEIGHT),
                      Club("telstar", 15, netherlands_telstar_football_logos_cc_data, NETHERLANDS_TELSTAR_FOOTBALL_LOGOS_CC_WIDTH, NETHERLANDS_TELSTAR_FOOTBALL_LOGOS_CC_HEIGHT),
                      Club("twente", 16, netherlands_twente_football_logos_cc_data, NETHERLANDS_TWENTE_FOOTBALL_LOGOS_CC_WIDTH, NETHERLANDS_TWENTE_FOOTBALL_LOGOS_CC_HEIGHT),
                      Club("willem II", 17, netherlands_willem_ii_football_logos_cc_data, NETHERLANDS_WILLEM_II_FOOTBALL_LOGOS_CC_WIDTH, NETHERLANDS_WILLEM_II_FOOTBALL_LOGOS_CC_HEIGHT) };

void setup() {
  Serial.begin(9600);

  display.init();
  display.setRotation(0);
  if (display.width() < display.height()) { display.setRotation(display.getRotation() ^ 1); }

  setZoom();

  Serial.print("display.width = ");
  Serial.print(String(display.width()));
  Serial.print(", ");
  Serial.print("display.height = ");
  Serial.print(String(display.height()));
  Serial.println();

  // Serial.print("zoom = ");
  // Serial.print(String(zoom));
  // Serial.print(", ");
  // Serial.print("zoomv = ");
  // Serial.print(String(zoomv));
  // Serial.println();

  // Serial.print("Size of clubs = ");
  int n = sizeof(clubList) / sizeof(clubList[0]);
  // Serial.println(n);
  // for (size_t i = 0; i < n; ++i) {
  //   clubList[i].serialPrint();
  // }

  offY = 24;
  dw = display.width() - (offY * (display.height() / display.width()));
  dh = display.height() - offY;

  scale = 0.9;

  bckColor = TFT_RED;

  display.begin();
}

void loop() {
  bckColor = TFT_RED;
  int n = sizeof(clubList) / sizeof(clubList[0]);
  for (size_t i = 0; i < n; ++i) {

    display.clear(TFT_RED);
    nul = drawClubZoomIn(&clubList[i]);
    // nul = drawClubZoomOut(&clubList[i]);
    delay(500);

    display.clear(TFT_RED);
    nul = drawClub(&clubList[i]);

    String clubname = clubList[i].name;
    clubname.toUpperCase();
    int clublen = clubname.length();
    display.setFont(&fonts::FreeSansBold12pt7b);
    display.setTextColor(TFT_WHITE, TFT_RED);
    display.setTextWrap(true, true);
    display.drawCenterString(clubname, (display.width()) / 2, (display.height() - 26));
    delay(2000);
  }
}