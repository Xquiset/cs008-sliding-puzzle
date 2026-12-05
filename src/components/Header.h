//
// Created by sk8er on 10/13/2026.
//

#ifndef INC_20_QUESTIONS_HEADER_H
#define INC_20_QUESTIONS_HEADER_H

#include "../AppManifest.h"

class Header : public ml::ComponentWith<AppManifest>, public ml::Themeable {
    ml::Rectangle _bg;
    ml::Text _label;

public:
    Header();

    explicit Header(const std::string &label);

    // ---- Getters ----
    ml::Rectangle &getBackground();

    sf::Vector2f getPosition() const override;

    sf::FloatRect getGlobalBounds() const override;

    ml::Text &getLabel();

    // ---- Setters ----
    void setPosition(const sf::Vector2f &pos) override;

    void setSize(const sf::Vector2f &size);

    // Malena required overrides
    void onThemeApplied(const ml::Theme &theme) override;

    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
};


#endif //INC_20_QUESTIONS_HEADER_H
