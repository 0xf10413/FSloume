#pragma once

#include <SFML/Graphics/Rect.hpp>
#include <SFML/System/Vector2.hpp>
#include <optional>
#include <ostream>

/* Collision functions */

float collideTwoCircles(sf::Vector2f M, float R, sf::Vector2f V,
                        sf::Vector2f Mp, float Rp, sf::Vector2f Vp, float dt);

/// First contact between a circle and another body
struct Contact {
  float t;             // time of the contact
  sf::Vector2f normal; // unit vector, from the other body to the circle
};

std::optional<Contact> collideCircleWithHalfDisc(sf::Vector2f C, float R,
                                                 sf::Vector2f Vc,
                                                 sf::Vector2f M, float r,
                                                 sf::Vector2f V, float dt);

sf::Vector2f bounceOnHalfDisc(sf::Vector2f V, sf::Vector2f Vc,
                              sf::Vector2f normal, float elasticity);

bool collideCircleWithPoint(sf::Vector2f M, float R, sf::Vector2f V,
                            sf::Vector2f Mp, float dt);

sf::Vector2f collideWithFixedRectangle(sf::FloatRect rect, sf::Vector2f Mp,
                                       float Rp, sf::Vector2f Vp, float dt);

bool collideTwoSegments(sf::Vector2f A, sf::Vector2f B, sf::Vector2f C,
                        sf::Vector2f D);

sf::Vector2f uncrushCircleFromHalfDisc(sf::Vector2f C, float R, sf::Vector2f M,
                                       float r, sf::Vector2f V);

bool isTrianglePositive(sf::Vector2f A, sf::Vector2f B, sf::Vector2f C);

/* sf::Vector2f utilities */
std::ostream &operator<<(std::ostream &out, const sf::Vector2f &v);

/* Misc utils */
inline float pow2(float a) { return a * a; }
