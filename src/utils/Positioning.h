//
// Created by sk8er on 12/4/2026.
//

#ifndef SLIDING_PUZZLE_POSITIONING_H
#define SLIDING_PUZZLE_POSITIONING_H

#include <Malena/Engine/Window/WindowManager.h>
#include <Malena/Traits/Spatial/Positionable.h>

class Positioning {
public:
    static void anchorHere(ml::Positionable &item) {
        const auto win = static_cast<sf::Vector2f>(ml::WindowManager::getWindow().getSize());
        const sf::FloatRect item_bounds = item.getGlobalBounds();
        const sf::Vector2f curr_offset = item_bounds.position + item_bounds.size / 2.f - win / 2.f;

        item.centerXInWindow(curr_offset.x);
        item.centerYInWindow(curr_offset.y);
    }
};

#endif //SLIDING_PUZZLE_POSITIONING_H
