// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
// Copyright (c) 2026 TheRepairForge
#pragma once
#include "pocketobi_bsl.h"

// Full menu state machine -- same shape as PocketOBI's ui_nav.h:
// activate() is the shared core (encoder click and a touch tap both call it), render()
// is always the caller's job. handleRotate()/handleClick() are NOT gated behind
// BOARD_HAS_ENCODER -- a touch-only board (CYD) drives them too, through serviceTouch().
void activate(UiState s, int idx);
void handleClick();
void handleRotate(int dir);
void handleBack();   // BACK_BTN short press
void goHome();       // BACK_BTN long press
#if BOARD_HAS_TOUCH
void mapTouch(int rawX, int rawY, int *sx, int *sy);   // raw XPT2046 -> screen pixels (calibrated)
void calibrateTouch();                                  // Settings > Calibrate touch
void serviceTouch();
#endif
