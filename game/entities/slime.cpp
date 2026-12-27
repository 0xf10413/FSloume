#include "entities/slime.h"
#include "config.h"
#include <algorithm>

Slime::Slime(bool alignLeft)
    : m_alignLeft(alignLeft), m_lost(false),
      m_movingh_status{MovingHStatus::STOPPED, MovingHStatus::STOPPED},
      m_movingv_status(), m_prev_movingv_status(), m_apec(0), m_moving_timer{},
      m_victories(0), m_shockwave_ready(false), m_clamp() {}

bool Slime::jump() {
  if (m_movingv_status != MovingVStatus::STOPPED)
    return false;
  m_onGround = false;
  m_vy -= CG::SLIME_JUMP_SPEED;
  m_movingv_status = MovingVStatus::JUMPING_WAIT;
  m_moving_timer[2] = 0;
  return true;
}

bool Slime::canGroundPound(bool tolerant) {
  if (!tolerant)
    return m_apec < CG::SLIME_HEIGHT_GROUND_POUND;
  return m_apec < CG::SLIME_HEIGHT_GROUND_POUND * .9;
}

/* Starts to cancel a jump */
bool Slime::antijump() {
  switch (m_movingv_status) {
  case MovingVStatus::STOPPED:
  case MovingVStatus::FORCE_JUMPING:
    return false;
  case MovingVStatus::JUMPING:
  case MovingVStatus::JUMPING_WAIT:
  case MovingVStatus::DOUBLE_JUMPING:
    m_movingv_status = MovingVStatus::FAST_LAND;
    break;
  case MovingVStatus::GROUND_POUND:
  case MovingVStatus::FAST_LAND:
    break;
  }

  m_vy = std::max(m_vy, 0.f);
  m_vy += 2 * CG::SLIME_JUMP_SPEED;
  return true;
}

bool Slime::groundPound() {
  switch (m_movingv_status) {
  case MovingVStatus::STOPPED:
  case MovingVStatus::FORCE_JUMPING:
  case MovingVStatus::GROUND_POUND:
  case MovingVStatus::JUMPING:
  case MovingVStatus::JUMPING_WAIT:
  case MovingVStatus::DOUBLE_JUMPING:
    return false;
  case MovingVStatus::FAST_LAND:
    break;
  }
  if (canGroundPound(false)) {
    m_movingv_status = MovingVStatus::GROUND_POUND;
    m_vy = -CG::SLIME_JUMP_SPEED / 2;
  }
  return true;
}

void Slime::prepareMove(const Command &command) {
  Direction dirh = Direction::NONE;
  Direction dirv = Direction::NONE;
  if (command.left != command.right)
    dirh = command.left ? LEFT : RIGHT;
  if (command.up != command.down)
    dirv = command.up ? UP : DOWN;

  /* Màj de la machine à états horizontale */
  for (int i = 0; i < 2; ++i) {
    if (dirh == i)
      switch (m_movingh_status[i]) {
      case MovingHStatus::STOPPED:
        m_movingh_status[i] = MovingHStatus::MOVING;
        break;
      case MovingHStatus::MOVING:
        break;
      case MovingHStatus::MOVING_WAIT:
        if (m_onGround && m_moving_timer[i] < CG::SLIME_TIME_BOOST)
          m_movingh_status[i] = MovingHStatus::MOVING_FAST;
        break;
      case MovingHStatus::MOVING_FAST:
        break;
      case MovingHStatus::FORCE_RETREAT:
        break;
      }
    else
      switch (m_movingh_status[i]) {
      case MovingHStatus::STOPPED:
        break;
      case MovingHStatus::MOVING:
        m_movingh_status[i] = MovingHStatus::MOVING_WAIT;
        m_moving_timer[i] = 0;
        break;
      case MovingHStatus::MOVING_WAIT:
        if (m_moving_timer[i] >= CG::SLIME_TIME_BOOST)
          m_movingh_status[i] = MovingHStatus::STOPPED;
        break;
      case MovingHStatus::MOVING_FAST:
        m_movingh_status[i] = MovingHStatus::STOPPED;
        break;
      case MovingHStatus::FORCE_RETREAT:
        break;
      }
  }

  /* Màj de la machine à états verticale */
  if (dirv == Direction::UP)
    switch (m_movingv_status) {
    case MovingVStatus::STOPPED:
      jump();
      break;
    case MovingVStatus::JUMPING:
      break;
    case MovingVStatus::JUMPING_WAIT:
      doubleJump();
      break;
    case MovingVStatus::DOUBLE_JUMPING:
      break;
    case MovingVStatus::FORCE_JUMPING:
      break;
    case MovingVStatus::FAST_LAND:
      m_apec = m_y;
      groundPound();
      break;
    case MovingVStatus::GROUND_POUND:
      break;
    }
  else if (dirv == DOWN)
    switch (m_movingv_status) {
    case MovingVStatus::STOPPED:
      break;
    case MovingVStatus::JUMPING_WAIT:
    case MovingVStatus::DOUBLE_JUMPING:
    case MovingVStatus::JUMPING:
      m_movingv_status = MovingVStatus::FAST_LAND;
      m_apec = m_y;
      antijump();
      break;
    case MovingVStatus::FORCE_JUMPING:
      break;
    case MovingVStatus::FAST_LAND:
      break;
    case MovingVStatus::GROUND_POUND:
      break;
    }
  else
    switch (m_movingv_status) {
    case MovingVStatus::STOPPED:
      break;
    case MovingVStatus::JUMPING:
      m_movingv_status = MovingVStatus::JUMPING_WAIT;
      break;
    case MovingVStatus::JUMPING_WAIT:
      break;
    case MovingVStatus::DOUBLE_JUMPING:
      break;
    case MovingVStatus::FORCE_JUMPING:
      break;
    case MovingVStatus::FAST_LAND:
      break;
    case MovingVStatus::GROUND_POUND:
      break;
    }
  /* Animation en cas de charge au sol */
  if (m_movingv_status == MovingVStatus::GROUND_POUND &&
      m_apec < CG::SLIME_HEIGHT_GROUND_POUND) {
    float mid_height = .33 * CG::HEIGHT + .66 * m_apec;
    if (m_y < m_apec)
      setTheta(sf::degrees(180 * (m_y - m_apec) / (CG::HEIGHT - m_apec) *
                           (m_alignLeft ? 1 : -1)));
    else if (m_y < mid_height) {
      setTheta(sf::degrees(360 * (m_y - mid_height) / (mid_height - m_apec) *
                           (m_alignLeft ? 1 : -1)));
      dirh = Direction::NONE;
    } else {
      setTheta(sf::radians(0));
      antijump();
      dirh = Direction::NONE;
    }
  }

  /* Animation en cas de retreat par shockwave */
  if (m_movingh_status[0] == MovingHStatus::FORCE_RETREAT ||
      m_movingh_status[1] == MovingHStatus::FORCE_RETREAT) {
    setTheta(
        sf::degrees(45 * m_y / CG::JUMP_MAX_HEIGHT * (m_alignLeft ? 1 : -1)));
  }

  /* Finalisation du mouvement horizontal */
  if (lockedRetreat())
    return;
  float dir_f = 0;
  if (dirh < Direction::UP) {
    dir_f = 2 * dirh - 1;
    if (m_movingh_status[dirh] == MovingHStatus::MOVING_FAST)
      dir_f *= 2;
  }
  m_vx = dir_f * CG::SLIME_HORIZONTAL_SPEED;
}

void Slime::move(float dt, bool fake) {
  /* Les pas simulés (prédiction) ne font pas avancer le temps */
  if (!fake)
    for (float &timer : m_moving_timer)
      timer += dt;

  /* Déplacement avec la vitesse */
  m_x += dt * m_vx;
  m_y += dt * m_vy;

  /* Perte de vitesse avec la gravité */
  if (!m_onGround)
    m_vy += CG::GRAVITY * dt;

  /* Clamping */
  if (m_x + CG::SLIME_WIDTH / 2 > m_clamp.position.x + m_clamp.size.x)
    m_x = m_clamp.position.x + m_clamp.size.x - CG::SLIME_WIDTH / 2;

  if (m_x - CG::SLIME_WIDTH / 2 < m_clamp.position.x)
    m_x = m_clamp.position.x + CG::SLIME_WIDTH / 2;

  if (m_y > m_clamp.position.y + m_clamp.size.y) // plus collision avec le sol
  {
    m_y = m_clamp.position.y + m_clamp.size.y;
    m_vy = 0;
    m_onGround = true;
    if (!fake && m_movingv_status == MovingVStatus::GROUND_POUND)
      m_shockwave_ready = true;
    if (!fake && lockedRetreat())
      m_movingh_status[0] = m_movingh_status[1] = MovingHStatus::STOPPED;
    m_movingv_status = MovingVStatus::STOPPED;
  }
}

bool Slime::lockedRetreat() {
  return m_movingh_status[0] == MovingHStatus::FORCE_RETREAT ||
         m_movingh_status[1] == MovingHStatus::FORCE_RETREAT;
}

bool Slime::doubleJump() {
  if (m_moving_timer[2] > CG::SLIME_DOUBLE_JUMP_TIME &&
      m_movingv_status == MovingVStatus::JUMPING_WAIT) {
    m_vy -= CG::SLIME_JUMP_SPEED;
    m_movingv_status = MovingVStatus::DOUBLE_JUMPING;
    return true;
  }
  return false;
}

void Slime::pushState() {
  Body::pushState();
  m_prev_movingv_status = m_movingv_status;
}

void Slime::popState() {
  Body::popState();
  m_movingv_status = m_prev_movingv_status;
}

void Slime::clampTo(const sf::FloatRect &rect) { m_clamp = rect; }

void Slime::setX(float x) { m_x = x; }

void Slime::setTheta(sf::Angle theta) { m_theta = theta; }

void Slime::setY(float y) { m_y = y; }

sf::Vector2f Slime::getPosition() const { return {m_x, m_y}; }
sf::Vector2f Slime::getSpeed() const { return {m_vx, m_vy}; }
sf::Angle Slime::getTheta() const { return m_theta; }
bool Slime::isLeft() const { return m_alignLeft; }

void Slime::reinit() {
  m_movingh_status[0] = MovingHStatus::STOPPED;
  m_movingh_status[1] = MovingHStatus::STOPPED;
  m_movingv_status = MovingVStatus::STOPPED;
  for (float &timer : m_moving_timer)
    timer = 0;
  Body::reinit();
}

void Slime::stopX() { m_vx = 0; }

void Slime::forceShock() {
  m_vy = -.5 * CG::SLIME_JUMP_SPEED;
  m_vx = m_alignLeft ? -CG::SLIME_HORIZONTAL_SPEED : CG::SLIME_HORIZONTAL_SPEED;
  m_movingv_status = MovingVStatus::FORCE_JUMPING;
  m_movingh_status[0] = MovingHStatus::FORCE_RETREAT;
  m_movingh_status[1] = MovingHStatus::FORCE_RETREAT;
  m_onGround = false;
}

bool Slime::fetchShockwave() {
  if (m_shockwave_ready) {
    m_shockwave_ready = false;
    return true;
  }
  return false;
}
