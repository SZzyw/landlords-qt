#include "handlogic.h"

#include "player.h"

#include <QMap>

namespace {

QMap<int,int> pointCounts(const Cards &cards)
{
    QMap<int,int> counts;
    for(const Card &card:cards.SortCard(Cards::Asc)){
        counts[(int)card.getPoint()]++;
    }
    return counts;
}

bool isConsecutive(const QVector<int> &points)
{
    if(points.isEmpty()){
        return false;
    }
    QVector<int> sorted = points;
    std::sort(sorted.begin(),sorted.end());
    for(int point:sorted){
        if(point >= Card::Card_2){
            return false;
        }
    }
    for(int i=1;i<sorted.size();++i){
        if(sorted[i] != sorted[i-1]+1){
            return false;
        }
    }
    return true;
}

Cards cardsOfPoint(const Cards &hand,int point,int count)
{
    Cards result;
    int added = 0;
    for(const Card &card:hand.SortCard(Cards::Asc)){
        if((int)card.getPoint() == point){
            result.add(card);
            ++added;
            if(added == count){
                break;
            }
        }
    }
    return result;
}

Cards findOfKind(const Cards &hand,int count,int minPoint,const QSet<int> &excluded = {})
{
    for(int point=Card::Card_3;point<Card::Card_End;++point){
        if(point <= minPoint || excluded.contains(point)){
            continue;
        }
        if(hand.PointCount((Card::CardPoint)point) >= count){
            return cardsOfPoint(hand,point,count);
        }
    }
    return Cards();
}

Cards findOfKindSafe(const Cards &hand,int count,int minPoint,const QSet<int> &excluded = {})
{
    for(int point=Card::Card_3;point<Card::Card_End;++point){
        if(point <= minPoint || excluded.contains(point)){
            continue;
        }
        if(hand.PointCount((Card::CardPoint)point) == count){
            return cardsOfPoint(hand,point,count);
        }
    }
    for(int point=Card::Card_3;point<Card::Card_End;++point){
        if(point <= minPoint || excluded.contains(point)){
            continue;
        }
        int samePointCount = hand.PointCount((Card::CardPoint)point);
        if(samePointCount > count && samePointCount < 4){
            return cardsOfPoint(hand,point,count);
        }
    }
    return Cards();
}

Cards findBomb(const Cards &hand,int minPoint)
{
    for(int point=Card::Card_3;point<=Card::Card_2;++point){
        if(point <= minPoint){
            continue;
        }
        if(hand.PointCount((Card::CardPoint)point) == 4){
            return cardsOfPoint(hand,point,4);
        }
    }
    return Cards();
}

Cards findJokerBomb(const Cards &hand)
{
    if(hand.PointCount(Card::Card_SJ) == 1 && hand.PointCount(Card::Card_BJ) == 1){
        Cards result;
        result.add(cardsOfPoint(hand,Card::Card_SJ,1));
        result.add(cardsOfPoint(hand,Card::Card_BJ,1));
        return result;
    }
    return Cards();
}

Cards findSequence(const Cards &hand,int duplicateCount,int length,int minHighPoint)
{
    for(int start=Card::Card_3;start+length-1<Card::Card_2;++start){
        int high = start+length-1;
        if(high <= minHighPoint){
            continue;
        }
        bool ok = true;
        for(int point=start;point<=high;++point){
            int samePointCount = hand.PointCount((Card::CardPoint)point);
            if(samePointCount < duplicateCount || samePointCount == 4){
                ok = false;
                break;
            }
        }
        if(!ok){
            continue;
        }
        Cards result;
        for(int point=start;point<=high;++point){
            result.add(cardsOfPoint(hand,point,duplicateCount));
        }
        return result;
    }
    return Cards();
}

Cards findBestSequence(const Cards &hand,int duplicateCount,int minLength,int minHighPoint = 0)
{
    int maxLength = qMin(12,hand.CardCount()/duplicateCount);
    for(int length=maxLength;length>=minLength;--length){
        Cards result = findSequence(hand,duplicateCount,length,minHighPoint);
        if(!result.isEmpty()){
            return result;
        }
    }
    return Cards();
}

Cards findTripleSingle(const Cards &hand,int minTriplePoint)
{
    Cards triple = findOfKindSafe(hand,3,minTriplePoint);
    if(triple.isEmpty()){
        return Cards();
    }

    int triplePoint = (int)triple.MinPoint();
    Cards single = findOfKindSafe(hand,1,0,{triplePoint});
    if(single.isEmpty()){
        return Cards();
    }

    Cards result;
    result.add(triple);
    result.add(single);
    return result;
}

Cards findTriplePair(const Cards &hand,int minTriplePoint)
{
    Cards triple = findOfKindSafe(hand,3,minTriplePoint);
    if(triple.isEmpty()){
        return Cards();
    }

    int triplePoint = (int)triple.MinPoint();
    Cards pair = findOfKindSafe(hand,2,0,{triplePoint});
    if(pair.isEmpty()){
        return Cards();
    }

    Cards result;
    result.add(triple);
    result.add(pair);
    return result;
}

bool canFinishWith(const Cards &hand,const Cards &cards)
{
    return !cards.isEmpty()
        && cards.CardCount() == hand.CardCount()
        && hand.contains(cards);
}

bool sameFarmerTeam(Player *first,Player *second)
{
    return first != nullptr
        && second != nullptr
        && first != second
        && first->getRole() == Player::Farmer
        && second->getRole() == Player::Farmer;
}

Cards betterLeadCards(const Cards &best,const Cards &candidate)
{
    if(candidate.isEmpty()){
        return best;
    }
    if(best.isEmpty()){
        return candidate;
    }
    if(candidate.CardCount() != best.CardCount()){
        return candidate.CardCount() > best.CardCount() ? candidate : best;
    }

    HandInfo bestInfo = HandLogic::analyze(best);
    HandInfo candidateInfo = HandLogic::analyze(candidate);
    return candidateInfo.mainPoint < bestInfo.mainPoint ? candidate : best;
}

Cards chooseLeadCards(const Cards &hand)
{
    if(hand.isEmpty()){
        return Cards();
    }

    if(HandLogic::analyze(hand).isValid()){
        return hand;
    }

    Cards best;
    best = betterLeadCards(best,findBestSequence(hand,1,5));
    best = betterLeadCards(best,findBestSequence(hand,2,3));
    best = betterLeadCards(best,findBestSequence(hand,3,2));
    best = betterLeadCards(best,findTriplePair(hand,0));
    best = betterLeadCards(best,findTripleSingle(hand,0));
    best = betterLeadCards(best,findOfKindSafe(hand,3,0));
    best = betterLeadCards(best,findOfKindSafe(hand,2,0));
    best = betterLeadCards(best,findOfKindSafe(hand,1,0));
    if(!best.isEmpty()){
        return best;
    }

    Cards bomb = findBomb(hand,0);
    if(!bomb.isEmpty()){
        return bomb;
    }
    Cards jokerBomb = findJokerBomb(hand);
    if(!jokerBomb.isEmpty()){
        return jokerBomb;
    }
    return findOfKind(hand,1,0);
}

Cards findCounterCards(const Cards &hand,const HandInfo &target)
{
    Cards result;
    switch(target.type){
    case HandInfo::Single:
        return findOfKindSafe(hand,1,target.mainPoint);
    case HandInfo::Pair:
        return findOfKindSafe(hand,2,target.mainPoint);
    case HandInfo::Triple:
        return findOfKindSafe(hand,3,target.mainPoint);
    case HandInfo::TripleSingle:
        return findTripleSingle(hand,target.mainPoint);
    case HandInfo::TriplePair:
        return findTriplePair(hand,target.mainPoint);
    case HandInfo::Straight:
        return findSequence(hand,1,target.chainLength,target.mainPoint);
    case HandInfo::PairStraight:
        return findSequence(hand,2,target.chainLength,target.mainPoint);
    case HandInfo::Plane:
        return findSequence(hand,3,target.chainLength,target.mainPoint);
    case HandInfo::Bomb:
        result = findBomb(hand,target.mainPoint);
        if(result.isEmpty()){
            result = findJokerBomb(hand);
        }
        return result;
    case HandInfo::JokerBomb:
    case HandInfo::Invalid:
        return Cards();
    }
    return Cards();
}

} // namespace

HandInfo HandLogic::analyze(const Cards &cards)
{
    HandInfo info;
    info.cardCount = cards.CardCount();
    if(info.cardCount == 0){
        return info;
    }

    QMap<int,int> counts = pointCounts(cards);
    QVector<int> singles;
    QVector<int> pairs;
    QVector<int> triples;
    QVector<int> fours;
    for(auto it=counts.cbegin();it!=counts.cend();++it){
        if(it.value() == 1){
            singles << it.key();
        }
        else if(it.value() == 2){
            pairs << it.key();
        }
        else if(it.value() == 3){
            triples << it.key();
        }
        else if(it.value() == 4){
            fours << it.key();
        }
    }

    if(info.cardCount == 2
        && counts.contains(Card::Card_SJ)
        && counts.contains(Card::Card_BJ)){
        info.type = HandInfo::JokerBomb;
        info.mainPoint = Card::Card_BJ;
        return info;
    }

    if(info.cardCount == 4 && fours.size() == 1){
        info.type = HandInfo::Bomb;
        info.mainPoint = fours.first();
        return info;
    }

    if(info.cardCount == 1){
        info.type = HandInfo::Single;
        info.mainPoint = counts.firstKey();
        return info;
    }

    if(info.cardCount == 2 && pairs.size() == 1){
        info.type = HandInfo::Pair;
        info.mainPoint = pairs.first();
        return info;
    }

    if(info.cardCount == 3 && triples.size() == 1){
        info.type = HandInfo::Triple;
        info.mainPoint = triples.first();
        return info;
    }

    if(info.cardCount == 4 && triples.size() == 1 && singles.size() == 1){
        info.type = HandInfo::TripleSingle;
        info.mainPoint = triples.first();
        return info;
    }

    if(info.cardCount == 5 && triples.size() == 1 && pairs.size() == 1){
        info.type = HandInfo::TriplePair;
        info.mainPoint = triples.first();
        return info;
    }

    if(info.cardCount >= 5 && counts.size() == info.cardCount && isConsecutive(counts.keys().toVector())){
        info.type = HandInfo::Straight;
        info.mainPoint = counts.lastKey();
        info.chainLength = info.cardCount;
        return info;
    }

    if(info.cardCount >= 6 && info.cardCount % 2 == 0 && pairs.size() == info.cardCount/2
        && isConsecutive(pairs)){
        info.type = HandInfo::PairStraight;
        info.mainPoint = pairs.last();
        info.chainLength = pairs.size();
        return info;
    }

    if(info.cardCount >= 6 && info.cardCount % 3 == 0 && triples.size() == info.cardCount/3
        && isConsecutive(triples)){
        info.type = HandInfo::Plane;
        info.mainPoint = triples.last();
        info.chainLength = triples.size();
        return info;
    }

    return info;
}

bool HandLogic::canBeat(const Cards &candidate,const Cards &target)
{
    HandInfo cand = analyze(candidate);
    HandInfo base = analyze(target);
    if(!cand.isValid()){
        return false;
    }
    if(!base.isValid()){
        return true;
    }
    if(cand.type == HandInfo::JokerBomb){
        return base.type != HandInfo::JokerBomb;
    }
    if(base.type == HandInfo::JokerBomb){
        return false;
    }
    if(cand.type == HandInfo::Bomb){
        if(base.type == HandInfo::Bomb){
            return cand.mainPoint > base.mainPoint;
        }
        return true;
    }
    if(base.type == HandInfo::Bomb){
        return false;
    }
    return cand.type == base.type
        && cand.cardCount == base.cardCount
        && cand.chainLength == base.chainLength
        && cand.mainPoint > base.mainPoint;
}

Cards HandLogic::chooseRobotCards(const Cards &hand,const Cards &pending,Player *currentPlayer,Player *pendingPlayer)
{
    bool canLead = pending.isEmpty() || pendingPlayer == nullptr || pendingPlayer == currentPlayer;
    if(canLead){
        return chooseLeadCards(hand);
    }

    HandInfo target = analyze(pending);
    if(!target.isValid()){
        return Cards();
    }

    Cards result = findCounterCards(hand,target);
    if(sameFarmerTeam(currentPlayer,pendingPlayer)){
        return canFinishWith(hand,result) ? result : Cards();
    }

    if(result.isEmpty()
        && target.type != HandInfo::Bomb
        && target.type != HandInfo::JokerBomb){
        result = findBomb(hand,0);
        if(result.isEmpty()){
            result = findJokerBomb(hand);
        }
    }
    return result;
}
