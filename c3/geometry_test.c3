module microui::geometry_test @test;
import microui::geometry;

fn void struct_layout_matches_c()
{
	assert(Vec2::size == 8);
	assert(Rect::size == 16);
}

fn void expand_grows_every_side()
{
	Rect r = { 10, 20, 30, 40 };
	assert(member_eq(geometry::expand_rect(r, 1), (Rect){ 9, 19, 32, 42 }));
	assert(member_eq(geometry::expand_rect(r, -5), (Rect){ 15, 25, 20, 30 }));
}

fn void intersect_overlapping()
{
	Rect r = geometry::intersect_rects({ 0, 0, 10, 10 }, { 5, 6, 10, 10 });
	assert(member_eq(r, (Rect){ 5, 6, 5, 4 }));
}

fn void intersect_disjoint_is_empty()
{
	Rect r = geometry::intersect_rects({ 0, 0, 10, 10 }, { 20, 30, 5, 5 });
	assert(member_eq(r, (Rect){ 20, 30, 0, 0 }));
}

fn void overlap_excludes_far_edge()
{
	Rect r = { 10, 10, 5, 5 };
	assert(geometry::rect_overlaps_vec2(r, { 10, 10 }) == 1);
	assert(geometry::rect_overlaps_vec2(r, { 14, 14 }) == 1);
	assert(geometry::rect_overlaps_vec2(r, { 15, 14 }) == 0);
}
