#pragma once

using namespace sf;

// SFML has no rounded rectangle. This fills `shape` with the points of a rectangle
// from (0, 0) to `size` with rounded corners (radius 0 = square corners).
//
// - The radius is limited to half of the shorter side (so a large radius gives a "pill").
// - Position, colors and outline of the shape are not touched.
// - Points that coincide (they appear in a pill shape) are removed: they would break
//   the outline calculation of SFML.
namespace ui
{
	void makeRoundedRect(sf::ConvexShape& shape, sf::Vector2f size, float radius);
}