#include "math/geometry_functions.hpp"


float barycenter_area(int ax, int ay, int bx, int by, int cx, int cy) {
	return -0.5 * ((by - ay) * (bx + ax) + (cy - by) * (cx + bx) + (ay - cy) * (ax + cx));
}