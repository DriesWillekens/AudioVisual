#pragma once
#include "effects/Effect.h"

#include <QStringList>
#include <functional>
#include <map>
#include <memory>

namespace wavelab {

    // Factory-pattern: maakt effecten aan op basis van hun naam.
    // Een nieuw effect toevoegen = één regel in de constructor.
    class EffectFactory
    {
    public:
        using Creator = std::function<std::unique_ptr<Effect>()>;

        EffectFactory();

        QStringList names() const;
        std::unique_ptr<Effect> create(const QString &name) const;  // nullptr als onbekend

    private:
        void registerEffect(const QString &name, Creator creator);

        std::map<QString, Creator> m_creators;
        QStringList m_order;  // volgorde zoals getoond in de UI
    };

}
