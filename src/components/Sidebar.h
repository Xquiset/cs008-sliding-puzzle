//
// Created by sk8er on 12/4/2026.
//

#ifndef SLIDING_PUZZLE_MENULIST_H
#define SLIDING_PUZZLE_MENULIST_H

#include <Malena/Core/Component.h>
#include <Malena/Graphics/Controls/List.h>

#include "Card.h"
#include "../AppManifest.h"

class Sidebar : public ml::ComponentWith<AppManifest>, public ml::Themeable {
    Card _card;
    ml::ListWith<AppManifest> _list;

    std::vector<std::unique_ptr<ml::RectangleWith<AppManifest> > > _spacers;
    float _item_gap = 10.f;

public:
    Sidebar();

    // ---- Getters ----
    sf::Vector2f getPosition() const override;

    sf::FloatRect getGlobalBounds() const override;

    // ---- Setters ----
    void setPosition(const sf::Vector2f &position) override;

    void setSize(const sf::Vector2f &size);

    void addItem(Core &item);

    void addMenuItem(const std::string &label, const std::string &description = "",
                     const std::function<void()> &callback = nullptr);

    // Malena require overrides
    void onThemeApplied(const ml::Theme &theme) override;

    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
};


#endif //SLIDING_PUZZLE_MENULIST_H
