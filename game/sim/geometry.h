#pragma once

#include <SFML/Graphics/Rect.hpp>
#include <SFML/System/Vector2.hpp>
#include <ostream>

/* Fonctions de collisions */

float collideTwoCircles(sf::Vector2f M, float R, sf::Vector2f V,
                        sf::Vector2f Mp, float Rp, sf::Vector2f Vp, float dt);

bool collideCircleWithPoint(sf::Vector2f M, float R, sf::Vector2f V,
                            sf::Vector2f Mp, float dt);

sf::Vector2f collideWithFixRectangle(sf::FloatRect rect, sf::Vector2f Mp,
                                     float R, sf::Vector2f Vp, float dt);

bool collideTwoSegments(sf::Vector2f A, sf::Vector2f B, sf::Vector2f C,
                        sf::Vector2f D);

sf::Vector2f uncrushCircleFromRecAndCircle(sf::Vector2f M, float R,
                                           sf::Vector2f Vp, sf::Vector2f Mp,
                                           float Rp);

bool isTriangleDirect(sf::Vector2f A, sf::Vector2f B, sf::Vector2f C);

/* Utilitaires sur les sf::Vector2f */
std::ostream &operator<<(std::ostream &out, const sf::Vector2f &v);

/* Misc utils */
inline float pow2(float a) { return a * a; }
