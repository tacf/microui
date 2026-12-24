module microui::geometry;

// Layouts must match mu_Vec2 and mu_Rect in microui.h
struct Vec2
{
	CInt x, y;
}

struct Rect
{
	CInt x, y, w, h;
}

fn Rect expand_rect(Rect rect, CInt n) @export("mu_expand_rect")
{
	return { rect.x - n, rect.y - n, rect.w + n * 2, rect.h + n * 2 };
}

// Disjoint rects produce a zero sized result
fn Rect intersect_rects(Rect r1, Rect r2) @export("mu_intersect_rects")
{
	CInt x1 = max(r1.x, r2.x);
	CInt y1 = max(r1.y, r2.y);
	CInt x2 = max(x1, min(r1.x + r1.w, r2.x + r2.w));
	CInt y2 = max(y1, min(r1.y + r1.h, r2.y + r2.h));
	return { x1, y1, x2 - x1, y2 - y1 };
}

// Returns CInt because the C side expects an int, not a bool
fn CInt rect_overlaps_vec2(Rect r, Vec2 p) @export("mu_rect_overlaps_vec2")
{
	return (CInt)(p.x >= r.x && p.x < r.x + r.w && p.y >= r.y && p.y < r.y + r.h);
}
