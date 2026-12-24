/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

struct MenuFrameSize
{
	int Width;
	int Height;
};

MenuFrameSize Menu_Frame_Size(int width, int height, bool wholemultiple);
