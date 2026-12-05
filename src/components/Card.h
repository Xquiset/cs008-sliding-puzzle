//
// Created by sk8er on 10/13/2026.
//

#ifndef INC_20_QUESTIONS_CARD_H
#define INC_20_QUESTIONS_CARD_H

#include "../AppManifest.h"

class Card : public ml::ComponentWith<AppManifest>, public ml::Themeable {
    ml::Rectangle _bg;

public:
    Card();

    // ---- Getters ----
    ml::Rectangle &getBackground();

    sf::Vector2f getPosition() const override;

    sf::FloatRect getGlobalBounds() const override;

    // ---- Setters ----
    void setPosition(const sf::Vector2f &position) override;

    void setSize(const sf::Vector2f &size);

    // Malena required overrides
    void onThemeApplied(const ml::Theme &theme) override;

    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
};


#endif //INC_20_QUESTIONS_CARD_H
