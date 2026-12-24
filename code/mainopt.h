/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

bool Change_Display_Mode(int width, int height);
void Enter_Menu_Frame(bool mapready = true);
void Leave_Menu_Frame(void);
bool Menu_Frame_Active(void);
void Main_Options_Dialog(void);
