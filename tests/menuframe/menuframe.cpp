/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

// Holds the menu frame to the game frame's shape and to a size the menu artwork fits in.
// Needs no game data.

#include "menuframe.h"

#include "doctest/doctest.h"

#include <cmath>
#include <initializer_list>

namespace {

void Check_Size(int width, int height, bool wholemultiple, int menuwidth, int menuheight)
{
	INFO("game frame ", width, "x", height, wholemultiple ? ", whole multiples" : "");
	MenuFrameSize const size = Menu_Frame_Size(width, height, wholemultiple);
	CHECK(size.Width == menuwidth);
	CHECK(size.Height == menuheight);
}

}


TEST_CASE("a wide frame keeps its shape at the height of the menu artwork")
{
	Check_Size(1280, 720, false, 711, 400);
	Check_Size(1920, 1080, false, 711, 400);
	Check_Size(1280, 800, false, 640, 400);
	Check_Size(3440, 1440, false, 956, 400);
}


TEST_CASE("a narrow frame keeps its shape at the width of the menu artwork")
{
	Check_Size(1024, 768, false, 640, 480);
	Check_Size(1280, 1024, false, 640, 512);
}


TEST_CASE("a frame with no room to enlarge the artwork is left alone")
{
	Check_Size(640, 400, false, 640, 400);
	Check_Size(640, 480, false, 640, 480);
	Check_Size(1280, 400, false, 1280, 400);
	Check_Size(1280, 720, true, 1280, 720);
}


TEST_CASE("whole multiples divide the frame by a whole number")
{
	Check_Size(1920, 1080, true, 960, 540);
	Check_Size(2560, 1440, true, 853, 480);
}


TEST_CASE("the artwork always fits and the shape holds to within a pixel")
{
	for (int width = 640; width <= 3840; width += 37) {
		for (int height = 400; height <= 2160; height += 41) {
			for (bool wholemultiple : {false, true}) {
				INFO("game frame ", width, "x", height, wholemultiple ? ", whole multiples" : "");
				MenuFrameSize const size = Menu_Frame_Size(width, height, wholemultiple);
				CHECK(size.Width >= 640);
				CHECK(size.Height >= 400);
				CHECK(size.Width <= width);
				CHECK(size.Height <= height);
				CHECK(std::abs((double)size.Width * height - (double)size.Height * width) <= (width + height) / 2.0);
			}
		}
	}
}
