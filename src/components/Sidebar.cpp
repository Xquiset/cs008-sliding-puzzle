//
// Created by sk8er on 12/4/2026.
//

#include "Sidebar.h"

Sidebar::Sidebar() {
    _list.setFont(get(Fonts::Main));
    _list.setPadding(25.f);
    _list.setShowDividers(false);
}

sf::Vector2f Sidebar::getPosition() const {
    return _card.getPosition();
}

sf::FloatRect Sidebar::getGlobalBounds() const {
    return _card.getGlobalBounds();
}

void Sidebar::setPosition(const sf::Vector2f &position) {
    _card.setPosition(position);

    _list.setPosition({position.x, position.y + 10.f});
    _list.centerHorizontally(_card);
}

void Sidebar::setSize(const sf::Vector2f &size) {
    _card.setSize(size);

    _list.setSize({
        _card.getGlobalBounds().size.x - 10.f, _card.getGlobalBounds().size.y - _card.getGlobalBounds().size.y / 3.f
    });

    _list.setPosition({_card.getPosition().x, _card.getPosition().y + 10.f});
    _list.centerHorizontally(_card);
}

void Sidebar::addItem(Core &item) {
    if (_list.rowCount() > 0) {
        // no gap above the first item
        auto spacer = std::make_unique<ml::RectangleWith<AppManifest> >();
        spacer->setSize({1.f, _item_gap});
        spacer->setFillColor(sf::Color::Transparent);
        spacer->setEnabled(false);
        _list.add(*spacer);
        _spacers.push_back(std::move(spacer));
    }

    _list.add(item);
    item.centerHorizontally(_list);
}

void Sidebar::onThemeApplied(const ml::Theme &theme) {
}

void Sidebar::draw(sf::RenderTarget &target, const sf::RenderStates states) const {
    target.draw(_card, states);
    target.draw(_list, states);
}
