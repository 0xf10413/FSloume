#include "sim/geometry.h"
#include "config.h"
#include <algorithm>
#include <cmath>

/* Intersection between two moving circles. Naming:
 * First circle: center M, radius R, speed V
 * Second circle: center M' (written Mp), radius R' (written Rp), speed V' (Vp)
 * for a time from 0 to dt
 * Returns the collision time if it exists, -1 otherwise
 **/
float collideTwoCircles(sf::Vector2f M, float R, sf::Vector2f V,
                        sf::Vector2f Mp, float Rp, sf::Vector2f Vp, float dt) {
  /* It can be shown that finding an intersection time amounts to
   * finding the smallest root of a quadratic */
  sf::Vector2f delta_v = Vp - V;
  float RppR2 = pow2(R + Rp);
  sf::Vector2f MpM = Mp - M;
  float a = delta_v.lengthSquared();
  float b = 2 * MpM.dot(delta_v);
  float c = MpM.lengthSquared() - RppR2;

  if (a == 0.) // Not a quadratic
  {
    if (b == 0.) // No solution
      return -1;
    float t = -c / b;
    if (t < 0. || t > dt) // Outside the considered interval
      return -1;
    return -c / b;
  }

  float delta = b * b - 4 * a * c;
  if (delta < 0) // No solution
    return -1.;

  float t_min = (-b - std::sqrt(delta)) / (2 * a);
  float t_max = (-b + std::sqrt(delta)) / (2 * a);
  if (t_min > dt || t_max < 0.) // Outside the considered interval
    return -1;
  return std::max(0.f, t_min);
}

/* Intersection between a moving half-disc, flat side down, and a moving circle.
 * Naming:
 *  Half-disc: middle of the flat side C, radius R, speed Vc
 *  Circle: center M, radius r, speed V
 * for a time from 0 to dt
 * Returns the first contact, if there is one
 **/
std::optional<Contact> collideCircleWithHalfDisc(sf::Vector2f C, float R,
                                                 sf::Vector2f Vc,
                                                 sf::Vector2f M, float r,
                                                 sf::Vector2f V, float dt) {
  /* Seen from the half-disc, only the circle moves */
  const sf::Vector2f CM = M - C;
  const sf::Vector2f u = V - Vc;
  std::optional<Contact> first;
  const auto keepFirst = [&](float t, sf::Vector2f normal) {
    if (!first || t < first->t)
      first = {t, normal};
  };

  /* Round top */
  const float t_top = collideTwoCircles(C, R, Vc, M, r, V, dt);
  if (t_top >= 0) {
    const sf::Vector2f contact = CM + t_top * u;
    if (contact.y <= 0)
      keepFirst(t_top, contact.lengthSquared() > 0 ? contact.normalized()
                                                   : sf::Vector2f(0, -1));
  }

  /* Flat side */
  if (CM.y > 0 && u.y < 0) {
    const float t = std::max(0.f, (r - CM.y) / u.y);
    if (t <= dt && std::abs(CM.x + t * u.x) <= R)
      keepFirst(t, {0, 1});
  }

  /* Corners: only from the outside, the rest belongs to the flat side */
  for (const float side : {-1.f, 1.f}) {
    const sf::Vector2f corner(side * R, 0);
    const float t = collideTwoCircles(C + corner, 0, Vc, M, r, V, dt);
    if (t < 0)
      continue;
    const sf::Vector2f contact = CM + t * u - corner;
    if (contact.y > 0 && side * contact.x > 0 && contact.dot(u) < 0)
      keepFirst(t, contact.normalized());
  }

  return first;
}

/* Returns the speed of a circle (speed V) after a bounce on a half-disc (speed
 * Vc), much heavier. The normal is that of the contact.
 * cf. https://en.wikipedia.org/wiki/Elastic_collision */
sf::Vector2f bounceOnHalfDisc(sf::Vector2f V, sf::Vector2f Vc,
                              sf::Vector2f normal, float elasticity) {
  sf::Vector2f W = elasticity * (V - 2 * (V - Vc).dot(normal) * normal);

  /* From below, the elasticity may leave the circle slower than a falling
   * half-disc, which would hit it again and again */
  if (normal.y > 0)
    W += std::max(0.f, (Vc - W).dot(normal)) * normal;
  return W;
}

bool operator<=(sf::Vector2f A, sf::Vector2f B) {
  return (A.x < B.x) || (A.x == B.x && A.y < B.y);
}

bool isinf(sf::Vector2f A) { return std::isinf(A.x) || std::isinf(A.y); }

bool isNaN(sf::Vector2f A) { return std::isnan(A.x) || std::isnan(A.y); }

/* Returns true iff ABC is positively oriented */
bool isTrianglePositive(sf::Vector2f A, sf::Vector2f B, sf::Vector2f C) {
  /* If one of the points is undefined, so is the triangle.
   * It is therefore not positively oriented (nor negatively oriented)
   */
  if (isNaN(A) || isNaN(B) || isNaN(C))
    return false;

  /* Infinite triangles are tricky.
   * For now, treat them like undefined triangles */
  if (isinf(A) || isinf(B) || isinf(C))
    return false;

  /* A non-flat ABC is positively oriented iff the oriented angle AB,AC is
   * positive */
  /* If flat, it is positively oriented iff the points are in the same order */
  float AB_AC = (B - A).cross(C - A);

  if (AB_AC > 0)
    return true;
  if (AB_AC < 0)
    return false;
  if (AB_AC == 0)
    return (A <= B && B <= C) || (B <= C && C <= A) || (C <= A && A <= B);
  return false;
}

/* Returns t such that A + tAB is the intersection point of
 * segments [AB] and [CD] if it exists and is unique, -1 otherwise
 * ... in a future version. For now, only checks for intersection
 */
bool collideTwoSegments(sf::Vector2f A, sf::Vector2f B, sf::Vector2f C,
                        sf::Vector2f D) {
  return (isTrianglePositive(A, B, C) == isTrianglePositive(A, D, B)) &&
         (isTrianglePositive(D, B, C) == isTrianglePositive(A, D, C));
}

/* Checks whether a moving circle passes through a point.
 * Naming:
 * * Moving circle with center M, radius R, speed V
 * * Fixed point with coordinates M' (written Mp)
 */
bool collideCircleWithPoint(sf::Vector2f M, float R, sf::Vector2f V,
                            sf::Vector2f Mp, float dt) {
  sf::Vector2f MMp = Mp - M;
  float a = V.lengthSquared();
  float b = -2 * MMp.dot(V);
  float c = MMp.lengthSquared() - R * R;

  if (a == 0) {
    if (b == 0)
      return false;
    return true; // -c/b
  }

  float delta = b * b - 4 * a * c;
  if (delta < 0)
    return false;
  float t_min = (-b - std::sqrt(delta)) / (2 * a);
  float t_max = (-b + std::sqrt(delta)) / (2 * a);

  return t_max >= 0 && t_min <= dt;
}

/* Intersection between a fixed rectangle and a moving circle.
 * Naming:
 *  Rectangle: described by an sf::FloatRect
 *  Circle: center M' (written Mp), radius R' (written Rp), speed V' (Vp)
 * for a time from 0 to dt
 * Returns the side or corner that was hit, as a direction from the center of
 * the rectangle: {0, -1} is the top side, {1, 1} the bottom right corner.
 * Returns {0, 0} if there is no collision
 **/
sf::Vector2f collideWithFixedRectangle(sf::FloatRect rect, sf::Vector2f Mp,
                                       float Rp, sf::Vector2f Vp, float dt) {
  /* Notable points of the disc */
  /*   B
   *  / \
   * A   C
   *  \ /
   *   D
   */
  sf::Vector2f Ap = Mp;
  Ap.x -= Rp; // left
  sf::Vector2f Bp = Mp;
  Bp.y -= Rp; // top
  sf::Vector2f Cp = Mp;
  Cp.x += Rp; // right
  sf::Vector2f Dp = Mp;
  Dp.y += Rp; // bottom

  sf::Vector2f Mp_tf = Mp + dt * Vp; // Final Mp
  sf::Vector2f Ap_tf = Mp_tf;
  Ap_tf.x -= Rp;
  sf::Vector2f Bp_tf = Mp_tf;
  Bp_tf.y -= Rp;
  sf::Vector2f Cp_tf = Mp_tf;
  Cp_tf.x += Rp;
  sf::Vector2f Dp_tf = Mp_tf;
  Dp_tf.y += Rp;

  /* Edges of the box */
  /* A--B
   * |  |
   * D--C
   */
  sf::Vector2f A(rect.position.x, rect.position.y);
  sf::Vector2f B(rect.position.x + rect.size.x, rect.position.y);
  sf::Vector2f C(rect.position.x + rect.size.x, rect.position.y + rect.size.y);
  sf::Vector2f D(rect.position.x, rect.position.y + rect.size.y);

  /* Two parts: collision with a corner or an edge */
  /* Four sub-parts each */

  /* Top edge collision */
  /* Test the bottom point of the disc */
  if (collideTwoSegments(A, B, Dp, Dp_tf))
    return {0, -1};

  /* Right edge collision */
  /* Test the left point of the disc */
  if (collideTwoSegments(B, C, Ap, Ap_tf))
    return {1, 0};

  /* Bottom edge collision */
  /* Test the top point of the disc */
  if (collideTwoSegments(C, D, Bp, Bp_tf))
    return {0, 1};

  /* Left edge collision */
  /* Test the right point of the disc */
  if (collideTwoSegments(D, A, Cp, Cp_tf))
    return {-1, 0};

  /* Top left corner collision */
  if (collideCircleWithPoint(Mp, Rp, Vp, A, dt))
    return {-1, -1};

  /* Top right corner collision */
  if (collideCircleWithPoint(Mp, Rp, Vp, B, dt))
    return {1, -1};

  /* Bottom right corner collision */
  if (collideCircleWithPoint(Mp, Rp, Vp, C, dt))
    return {1, 1};

  /* Bottom left corner collision */
  if (collideCircleWithPoint(Mp, Rp, Vp, D, dt))
    return {-1, 1};

  return {0, 0};
}

/* Returns the speed that frees a circle (M, r, V) stuck inside a half-disc
 * (C, R), or V if they do not overlap.
 * A circle whose center is below the flat side is left alone: bounces are
 * enough to keep it out. */
sf::Vector2f uncrushCircleFromHalfDisc(sf::Vector2f C, float R, sf::Vector2f M,
                                       float r, sf::Vector2f V) {
  const sf::Vector2f CM = M - C;
  if (CM.y > 0 || CM.lengthSquared() >= pow2(R + r))
    return V;

  /* Keep the same speed, but directed away from the half-disc */
  if (CM.lengthSquared() == 0)
    return {0, -V.length()};
  return V.length() / CM.length() * CM;
}

std::ostream &operator<<(std::ostream &out, const sf::Vector2f &v) {
  return out << "(" << v.x << ", " << v.y << ")";
}
