#include "effects/EffectFactory.h"
#include "effects/BarsEffect.h"
#include "effects/RadialEffect.h"

namespace wavelab {

    EffectFactory::EffectFactory()
    {
        registerEffect("Bars", [] { return std::make_unique<BarsEffect>(); });
        registerEffect("Radial", [] { return std::make_unique<RadialEffect>(); });
    }

    QStringList EffectFactory::names() const
    {
        return m_order;
    }

    std::unique_ptr<Effect> EffectFactory::create(const QString &name) const
    {
        const auto it = m_creators.find(name);
        if (it == m_creators.end())
            return nullptr;
        const Creator &creator = it->second;
        return creator();
    }

    void EffectFactory::registerEffect(const QString &name, Creator creator)
    {
        if (m_creators.emplace(name, std::move(creator)).second)
            m_order.append(name);
    }

}
