// practice


#include "UI/GM_AttributeWidget.h"

bool UGM_AttributeWidget::MatchesAttributes(const TTuple<FGameplayAttribute, FGameplayAttribute>& Pair) const
{
    return Attribute==Pair.Key&&MaxAttribute==Pair.Value;
}



