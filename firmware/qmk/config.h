// Copyright 2026 Bryce Campbell
// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

// Double-tap the side reset button (RSW1 drives the RP2040 RUN pin) to
// enter the UF2 bootloader - no need to open the case for BOOTSEL.
#define RP2040_BOOTLOADER_DOUBLE_TAP_RESET
#define RP2040_BOOTLOADER_DOUBLE_TAP_RESET_TIMEOUT 500U
