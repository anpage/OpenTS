/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "menuframe.h"

#include <algorithm>
#include <cmath>


// The title movies, the menu artwork and the largest menu screens are all this size.
static int const MENU_ART_WIDTH = 640;
static int const MENU_ART_HEIGHT = 400;


/// <summary>
/// Picks the frame the menus are drawn in, so that the presenter enlarges them to fill the
/// area the game's own frame covers.
/// </summary>
/// <param name="width">The width of the frame the game is played in.</param>
/// <param name="height">The height of the frame the game is played in.</param>
/// <param name="wholemultiple">Is the presenter limited to whole multiples?</param>
/// <returns>The smallest frame of the game frame's shape that holds the menu artwork, to the
/// nearest pixel. A game frame that leaves no room to enlarge the artwork comes back
/// unchanged.</returns>
MenuFrameSize Menu_Frame_Size(int width, int height, bool wholemultiple)
{
	double scale = std::min((double)width / MENU_ART_WIDTH, (double)height / MENU_ART_HEIGHT);
	if (wholemultiple) {
		scale = std::floor(scale);
	}

	if (scale <= 1.0) {
		return(MenuFrameSize{width, height});
	}

	return(MenuFrameSize{
		std::max((int)std::lround(width / scale), MENU_ART_WIDTH),
		std::max((int)std::lround(height / scale), MENU_ART_HEIGHT)
	});
}
