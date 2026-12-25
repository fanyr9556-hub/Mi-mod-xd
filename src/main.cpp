#include <Geode/Geode.hpp>
#include <Geode/modify/EditorPauseLayer.hpp>
#include <sstream>

using namespace geode::prelude;

class $modify(PegarPauseLayer, EditorPauseLayer) {
    void customSetup() {
        EditorPauseLayer::customSetup();

        auto win = CCDirector::get()->getWinSize();
        auto menu = CCMenu::create();
        menu->setPosition({0.f, 0.f});

        auto boton = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Pegar codigo"), this,
            menu_selector(PegarPauseLayer::onPegar)
        );
        boton->setPosition({win.width / 2, 25.f});
        menu->addChild(boton);
        this->addChild(menu, 100);
    }

    void onPegar(CCObject*) {
        auto texto = geode::utils::clipboard::read();
        auto inicio = texto.find("CG:");
        if (inicio == std::string::npos) {
            FLAlertLayer::create("Error", "No hay un codigo copiado.", "OK")->show();
            return;
        }

        auto win = CCDirector::get()->getWinSize();
        auto capa = m_editorLayer->m_objectLayer;
        float centro = (win.width / 2 - capa->getPositionX()) / capa->getScale();
        int base = static_cast<int>(centro / 30.f);

        std::istringstream entrada(texto.substr(inicio + 3));
        std::string parte, objetos;
        int total = 0;

        while (total < 500 && std::getline(entrada, parte, ';')) {
            std::istringstream datos(parte);
            int id, col, fila;
            char c1, c2;
            if (!(datos >> id >> c1 >> col >> c2 >> fila)) continue;
            if (id <= 0 || c1 != ',' || c2 != ',') continue;

            objetos += fmt::format("1,{},2,{},3,{};",
                id, (base + col) * 30 + 15, fila * 30 + 15);
            total++;
        }

        if (total == 0) {
            FLAlertLayer::create("Error", "El codigo no es valido.", "OK")->show();
            return;
        }

        m_editorLayer->createObjectsFromString(objetos, false, false);
        Notification::create(fmt::format("{} objetos creados", total))->show();
    }
};
