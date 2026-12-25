#pragma once

#include <Geode/Geode.hpp>
#include <Geode/modify/FLAlertLayer.hpp>

using namespace geode::prelude;

class $modify(MyFLAlertLayer, FLAlertLayer) {
    virtual void show();
};
