typedef set<pair<int, int> >::iterator iter;
struct PT
{
    int x, y;
    PT() : x(0), y(0) {}
    PT(int x, int y) : x(x), y(y) {}
    PT(const PT& rhs) : x(rhs.x), y(rhs.y) {}
    PT(const iter& p) : x(p->first), y(p->second) {}
    PT operator - (const PT& rhs) const
    {
        return PT(x - rhs.x, y - rhs.y);
    }
    bool operator == (const PT& rhs) const
    {
        return x == rhs.x && y == rhs.y;
    }
};
long long cross(PT a, PT b)
{
    return (long long) a.x * b.y - (long long) a.y * b.x;
}
long long dot(PT a, PT b)
{
    return (long long) a.x * b.x + (long long) a.y * b.y;
}
const bool KEEP_COLLINEAR = true; // false for strict hull vertices true to keep edge collinear points
inline int inside(set<pair<int, int>>& hull, const PT& p)
{
    int x = p.x, y = p.y;
    iter p1 = hull.lower_bound(make_pair(x, y));
    if (p1 == hull.end()) return 0;
    if (p1->first == x) {
        if (p1->second == y) return 1; // exact duplicate point
        if (p1 == hull.begin()) return 0;
        iter prv = prev(p1);
        if (KEEP_COLLINEAR && prv->first == x) return 0;
        return KEEP_COLLINEAR ? (y < p1->second) : (y <= p1->second);
    }
    if (p1 == hull.begin()) return 0;
    iter p2(p1--);
    long long cp = cross(p - PT(p1), PT(p2) - p);
    return KEEP_COLLINEAR ? (cp > 0) : (cp >= 0);
}
inline void del(set<pair<int, int>>& hull, iter it, long long& scross)
{
    if (hull.size() == 1)
    {
        hull.erase(it);return;
    }
    if (it == hull.begin())
    {
        iter p1 = it++;
        scross -= cross(p1, it);
        hull.erase(p1);
        return;
    }
    iter p1 = --it, p2 = ++it;
    if (++it == hull.end())
    {
        scross -= cross(p1, p2);
        hull.erase(p2);
        return;
    }
    scross -= cross(p1, p2) + cross(p2, it) - cross(p1, it);
    hull.erase(p2);
}
inline void add(set<pair<int, int>>& hull, iter it, long long& scross) {
    if (hull.size() == 1) return;
    if (it == hull.begin()) {
        iter p1 = it++;
        scross += cross(p1, it);
        return;
    }
    iter p1 = --it, p2 = ++it;
    if (++it == hull.end()) {
        scross += cross(p1, p2);
        return;
    }
    scross += cross(p1, p2) + cross(p2, it) - cross(p1, it);
}
inline void add(set<pair<int, int>>& hull, const PT& p, long long& scross) {
    if (inside(hull, p)) return;
    int x = p.x, y = p.y;
    auto res = hull.insert(make_pair(x, y));
    if (!res.second) return; // already in hull
    iter pnt = res.first, p1, p2;
    add(hull, pnt, scross);
    for ( ; ; del(hull, p2, scross)) {
        p1 = pnt;
        if (++p1 == hull.end()) break;
        p2 = p1;
        if (++p1 == hull.end()) break;
        long long cp = cross(PT(p2) - p, PT(p1) - p);
        if (KEEP_COLLINEAR ? (cp <= 0) : (cp < 0)) break;
    }
    for ( ; ; del(hull, p2, scross)) {
        if ((p1 = pnt) == hull.begin()) break;
        if (--p1 == hull.begin()) break;
        p2 = p1--;
        long long cp = cross(PT(p2) - p, PT(p1) - p);
        if (KEEP_COLLINEAR ? (cp >= 0) : (cp > 0)) break;
    }
}
// Reconstructs the convex hull in cyclic clockwise order (no duplicates)
vector<PT> get_cyclic_hull(const set<pair<int, int>>& uhull, const set<pair<int, int>>& dhull,long long area2) {
    vector<PT> hull;
    for (const auto& pt : uhull) {
        hull.pb(PT(pt.ff, pt.ss));
    }
    if (area2 == 0) return hull;
    for (const auto& pt : dhull) {
        PT cur(-pt.ff, -pt.ss);
        if (!hull.empty() && cur == hull.back()) continue;
        if (!hull.empty() && cur == hull.front()) continue;
        hull.pb(cur);
    }
    return hull;
}
// Calculates internal angles (in degrees) for a polygon given in cyclic order
vector<double> get_internal_angles(vector<PT> poly) {
    int n = poly.size();
    if (n < 3) return vector<double>(n, 0.0);
    // Ensure counter-clockwise (CCW) order via signed area
    long long area2 = 0;
    for (int i = 0; i < n; i++) {
        area2 += cross(poly[i], poly[(i + 1) % n]);
    }
    bool reversed_order = false;
    if (area2 < 0) {
        reverse(poly.begin(), poly.end());
        reversed_order = true;
    }
    const long double PI = acosl(-1.0L);
    vector<double> angles(n);
    for (int i = 0; i < n; i++) {
        PT A = poly[(i - 1 + n) % n];
        PT B = poly[i];
        PT C = poly[(i + 1) % n];
        PT u = A - B;
        PT v = C - B;
        long double rad = atan2l((long double)cross(v, u), (long double)dot(v, u));
        if (rad < 0) rad += 2.0L * PI;
        angles[i] = (double)(rad * 180.0L / PI);
    }
    if (reversed_order) {
        reverse(angles.begin(), angles.end());
    }
    return angles;
}
void solve()
{
    long long ucross = 0, dcross = 0;
    set<pair<int, int>> uhull, dhull;
    vector<PT> p(n + 1);
    for (int i = 1; i <= n; i++){
        add(uhull, PT(+p[i].x, +p[i].y), ucross);
        add(dhull, PT(-p[i].x, -p[i].y), dcross);}
    long long area2 = ucross + dcross; // Twice the area of the convex hull
    if (area2 == 0) {
        // Not a valid 2D polygon (fewer than 3 points, or all points are collinear)}
      // 1. Get cyclic hull and compute internal angles in cyclic order
    vector<PT> cyclic_hull = get_cyclic_hull(uhull, dhull,area2);
    vector<double> cyclic_angles = get_internal_angles(cyclic_hull);
    // Map each hull vertex to its internal angle
    map<pair<int, int>, double> angle_of;
    for (int i = 0; i < (int)cyclic_hull.size(); i++) {
        angle_of[{cyclic_hull[i].x, cyclic_hull[i].y}] = cyclic_angles[i];
    }
    vector<PT> hull_in_input_order;
    vector<double> angles_in_input_order;
    set<pair<int, int>> seen; // prevents duplicate input coordinates from printing twice
    for (int i = 1; i <= n; i++) {
        pair<int, int> key = {p[i].x, p[i].y};
        if (angle_of.count(key) && !seen.count(key)) {
            seen.insert(key);
            hull_in_input_order.pb(p[i]);
            angles_in_input_order.pb(angle_of[key]);
        }
    }
}
