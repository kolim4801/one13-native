/* Modified 2026-12-12 by the JA2 Native Port contributors: save-local stages for campaign side events. */
#ifndef JA2N_FIELD_WEB_SIDE_EVENT_H
#define JA2N_FIELD_WEB_SIDE_EVENT_H

#include "FieldWebConduct.h"

enum {
    FIELD_WEB_SIDE_EVENT_SIZE = 5,
    FIELD_WEB_SIDE_METAVIRA = 1,
    FIELD_WEB_SIDE_LEGION = 2,
    FIELD_WEB_SIDE_NIGHT_OPS = 3,
    FIELD_WEB_SIDE_OMERTA = 4,
    FIELD_WEB_SIDE_DRASSEN = 5,
    FIELD_WEB_SIDE_BIOHAZARD = 6,
    FIELD_WEB_SIDE_TRACONA = 7,
    FIELD_WEB_SIDE_TRACONA_EXPANDED = 8,
    FIELD_WEB_SIDE_BACK_TO_BUSINESS = 9,
    FIELD_WEB_SIDE_SHADY_JOB = 10,
    FIELD_WEB_SIDE_SIERRA_GORDA = 11,
    FIELD_WEB_SIDE_SOG69 = 12,
    FIELD_WEB_SIDE_URBAN_CHAOS = 13,
    FIELD_WEB_SIDE_VENGEANCE = 14,
    FIELD_WEB_SIDE_WILDFIRE = 15,
    FIELD_WEB_SIDE_DEIDRANNA_LIVES = 16,
    FIELD_WEB_SIDE_ARULCO_VACATIONS = 17,
    FIELD_WEB_SIDE_AIMNAS = 18,
    FIELD_WEB_SIDE_AFS = 19,
    FIELD_WEB_SIDE_RENEGADE = 20,
    FIELD_WEB_SIDE_BLOODY_GROUNDS = 21,
    FIELD_WEB_SIDE_FIGHT_FOR_FREEDOM = 22,
    FIELD_WEB_SIDE_SWEET_REVENGE = 23,
    FIELD_WEB_SIDE_SAN_AMARO = 24,
    FIELD_WEB_SIDE_CRITICAL_EDGE = 25,
    FIELD_WEB_SIDE_HARD_TO_DIE = 26,
    FIELD_WEB_SIDE_RUBICON = 27,
    FIELD_WEB_B2B_DELIVERY_PAY = 240,
    FIELD_WEB_B2B_SWAP_PAY = 120,
    FIELD_WEB_LEGION_OPEN_HOUR = 9,
    FIELD_WEB_LEGION_CLOSE_HOUR = 18,
    FIELD_WEB_NIGHT_DAWN = 7,
    FIELD_WEB_NIGHT_DUSK = 21,
    FIELD_WEB_NIGHT_BATTERY_OPEN = 1,
    FIELD_WEB_NIGHT_BATTERY_CLOSE = 2,
    FIELD_WEB_OMERTA_OPEN_HOUR = 10,
    FIELD_WEB_OMERTA_CLOSE_HOUR = 17,
    FIELD_WEB_DRASSEN_OPEN_HOUR = 9,
    FIELD_WEB_DRASSEN_CLOSE_HOUR = 16,
    FIELD_WEB_TRACONA_OPEN_HOUR = 8,
    FIELD_WEB_TRACONA_CLOSE_HOUR = 12,
    FIELD_WEB_SHADY_OPEN_HOUR = 8,
    FIELD_WEB_SHADY_CLOSE_HOUR = 12,
    FIELD_WEB_SIERRA_OPEN_HOUR = 7,
    FIELD_WEB_SIERRA_CLOSE_HOUR = 10,
    FIELD_WEB_SOG_OPEN_HOUR = 8,
    FIELD_WEB_SOG_CLOSE_HOUR = 10,
    FIELD_WEB_URBAN_OPEN_HOUR = 9,
    FIELD_WEB_URBAN_CLOSE_HOUR = 17,
    FIELD_WEB_VENGEANCE_OPEN_HOUR = 10,
    FIELD_WEB_VENGEANCE_CLOSE_HOUR = 16,
    FIELD_WEB_WILDFIRE_OPEN_HOUR = 8,
    FIELD_WEB_WILDFIRE_CLOSE_HOUR = 17,
    FIELD_WEB_DL_OPEN_HOUR = 9,
    FIELD_WEB_DL_CLOSE_HOUR = 17,
    FIELD_WEB_AV_OPEN_HOUR = 12,
    FIELD_WEB_AV_CLOSE_HOUR = 18,
    FIELD_WEB_SR_OPEN_HOUR = 8,
    FIELD_WEB_SR_CLOSE_HOUR = 16,
    FIELD_WEB_SA_OPEN_HOUR = 9,
    FIELD_WEB_SA_CLOSE_HOUR = 17,
    FIELD_WEB_CE_OPEN_HOUR = 8,
    FIELD_WEB_CE_CLOSE_HOUR = 18,
    FIELD_WEB_HD_OPEN_HOUR = 9,
    FIELD_WEB_HD_CLOSE_HOUR = 17,
    FIELD_WEB_RUBICON_EARLY_OPEN = 8,
    FIELD_WEB_RUBICON_EARLY_CLOSE = 12,
    FIELD_WEB_RUBICON_LATE_OPEN = 13,
    FIELD_WEB_RUBICON_LATE_CLOSE = 18
};

enum FieldWebSideStatus {
    FIELD_WEB_SIDE_REBUILD_OFFER = 1,
    FIELD_WEB_SIDE_TRADE_OFFER,
    FIELD_WEB_SIDE_WITHHELD,
    FIELD_WEB_SIDE_REBUILD_WAIT,
    FIELD_WEB_SIDE_MEDICAL_TRADE,
    FIELD_WEB_SIDE_MEDICAL_WAIT,
    FIELD_WEB_SIDE_AID_WAIT,
    FIELD_WEB_SIDE_SETTLED,
    FIELD_WEB_SIDE_DECLINED,
    FIELD_WEB_SIDE_LEGION_CREW,
    FIELD_WEB_SIDE_LEGION_WINDOW,
    FIELD_WEB_SIDE_LEGION_MISSED,
    FIELD_WEB_SIDE_NIGHT_RELAY,
    FIELD_WEB_SIDE_NIGHT_BATTERIES,
    FIELD_WEB_SIDE_NIGHT_DAY_DESK,
    FIELD_WEB_SIDE_NIGHT_MISSED,
    FIELD_WEB_SIDE_OMERTA_CACHE,
    FIELD_WEB_SIDE_OMERTA_REPORT,
    FIELD_WEB_SIDE_OMERTA_APOLOGY,
    FIELD_WEB_SIDE_OMERTA_MISSED,
    FIELD_WEB_SIDE_DRASSEN_RESERVED,
    FIELD_WEB_SIDE_DRASSEN_EARLY,
    FIELD_WEB_SIDE_DRASSEN_FULL,
    FIELD_WEB_SIDE_DRASSEN_WINDOW,
    FIELD_WEB_SIDE_DRASSEN_MISSED,
    FIELD_WEB_SIDE_BIOHAZARD_RESERVED,
    FIELD_WEB_SIDE_BIOHAZARD_EARLY,
    FIELD_WEB_SIDE_BIOHAZARD_FULL,
    FIELD_WEB_SIDE_BIOHAZARD_AID,
    FIELD_WEB_SIDE_BIOHAZARD_REOPENED,
    FIELD_WEB_SIDE_TRACONA_MORNING,
    FIELD_WEB_SIDE_TRACONA_SIGNAL,
    FIELD_WEB_SIDE_TRACONA_BATTERIES,
    FIELD_WEB_SIDE_TRACONA_FILED,
    FIELD_WEB_SIDE_EXPANDED_MAIN,
    FIELD_WEB_SIDE_EXPANDED_NEAR,
    FIELD_WEB_SIDE_EXPANDED_FORWARD,
    FIELD_WEB_SIDE_EXPANDED_DEPARTURE,
    FIELD_WEB_SIDE_EXPANDED_ARRIVAL,
    FIELD_WEB_SIDE_EXPANDED_RESTORED,
    FIELD_WEB_SIDE_B2B_DISPATCH,
    FIELD_WEB_SIDE_B2B_DELIVERY,
    FIELD_WEB_SIDE_B2B_TOOLS,
    FIELD_WEB_SIDE_B2B_CASH,
    FIELD_WEB_SIDE_B2B_PROOF,
    FIELD_WEB_SIDE_SHADY_STANDARD,
    FIELD_WEB_SIDE_SHADY_WINDOW,
    FIELD_WEB_SIDE_SHADY_SMALL,
    FIELD_WEB_SIDE_SHADY_WITHDRAWN,
    FIELD_WEB_SIDE_SHADY_MISSED,
    FIELD_WEB_SIDE_SIERRA_PICKUP,
    FIELD_WEB_SIDE_SIERRA_CALLBACK,
    FIELD_WEB_SIDE_SIERRA_SWAP,
    FIELD_WEB_SIDE_SIERRA_AID,
    FIELD_WEB_SIDE_SIERRA_REOPENED,
    FIELD_WEB_SIDE_SIERRA_MISSED,
    FIELD_WEB_SIDE_SOG_RESERVED,
    FIELD_WEB_SIDE_SOG_CONFIRM,
    FIELD_WEB_SIDE_SOG_WINDOW,
    FIELD_WEB_SIDE_SOG_REFUSED,
    FIELD_WEB_SIDE_SOG_MISSED,
    FIELD_WEB_SIDE_URBAN_SHARED,
    FIELD_WEB_SIDE_URBAN_TOOLS,
    FIELD_WEB_SIDE_URBAN_MEDICAL,
    FIELD_WEB_SIDE_URBAN_RETURN,
    FIELD_WEB_SIDE_URBAN_SERVICE,
    FIELD_WEB_SIDE_URBAN_REOPENED,
    FIELD_WEB_SIDE_VENGEANCE_BOOKED,
    FIELD_WEB_SIDE_VENGEANCE_CHECK_NEAR,
    FIELD_WEB_SIDE_VENGEANCE_CHECK_BENCH,
    FIELD_WEB_SIDE_VENGEANCE_REOPENED,
    FIELD_WEB_SIDE_WILDFIRE_BOOKED,
    FIELD_WEB_SIDE_WILDFIRE_SHORT,
    FIELD_WEB_SIDE_WILDFIRE_SMALL,
    FIELD_WEB_SIDE_WILDFIRE_REMAINING,
    FIELD_WEB_SIDE_WILDFIRE_DONATE,
    FIELD_WEB_SIDE_WILDFIRE_REOPENED,
    FIELD_WEB_SIDE_DL_BOOKED,
    FIELD_WEB_SIDE_DL_VERIFY,
    FIELD_WEB_SIDE_DL_DRAFT,
    FIELD_WEB_SIDE_DL_PUBLISHED,
    FIELD_WEB_SIDE_DL_COLLECTED,
    FIELD_WEB_SIDE_DL_UNVERIFIED,
    FIELD_WEB_SIDE_DL_RETRACTED_RUMOR,
    FIELD_WEB_SIDE_DL_RETRACTED_LOSS,
    FIELD_WEB_SIDE_AV_BOOKED,
    FIELD_WEB_SIDE_AV_TOOLS,
    FIELD_WEB_SIDE_AV_PROVISIONS,
    FIELD_WEB_SIDE_AV_REFUSED,
    FIELD_WEB_SIDE_AIMNAS_LOCAL_OFFER,
    FIELD_WEB_SIDE_AIMNAS_DISPATCH,
    FIELD_WEB_SIDE_AIMNAS_LONG,
    FIELD_WEB_SIDE_AIMNAS_LOCAL,
    FIELD_WEB_SIDE_AIMNAS_NEAR,
    FIELD_WEB_SIDE_AIMNAS_FAR,
    FIELD_WEB_SIDE_AIMNAS_RETURN,
    FIELD_WEB_SIDE_AIMNAS_REOPENED,
    FIELD_WEB_SIDE_AFS_LOCAL_OFFER,
    FIELD_WEB_SIDE_AFS_INVENTORY,
    FIELD_WEB_SIDE_AFS_BOOKED,
    FIELD_WEB_SIDE_AFS_PATCH,
    FIELD_WEB_SIDE_AFS_REPLACE,
    FIELD_WEB_SIDE_AFS_WORK,
    FIELD_WEB_SIDE_AFS_REOPENED,
    FIELD_WEB_SIDE_RR_INTRODUCTION,
    FIELD_WEB_SIDE_RR_REGISTERED,
    FIELD_WEB_SIDE_RR_TOOL_TRADE,
    FIELD_WEB_SIDE_RR_AID_TRADE,
    FIELD_WEB_SIDE_RR_DISPUTE,
    FIELD_WEB_SIDE_RR_REFUSED,
    FIELD_WEB_SIDE_RR_REFUSED_LOSS,
    FIELD_WEB_SIDE_BG_BOOKED,
    FIELD_WEB_SIDE_BG_TOOLS,
    FIELD_WEB_SIDE_BG_MEDICAL,
    FIELD_WEB_SIDE_BG_DISPUTE,
    FIELD_WEB_SIDE_BG_REFUSED,
    FIELD_WEB_SIDE_BG_REFUSED_LOSS,
    FIELD_WEB_SIDE_FFF_DISPATCH,
    FIELD_WEB_SIDE_FFF_TRANSPORT,
    FIELD_WEB_SIDE_FFF_TOOLS,
    FIELD_WEB_SIDE_FFF_MEDICAL,
    FIELD_WEB_SIDE_FFF_DISPUTE,
    FIELD_WEB_SIDE_FFF_REFUSED,
    FIELD_WEB_SIDE_FFF_REFUSED_LOSS,
    FIELD_WEB_SIDE_FFF_REOPENED,
    FIELD_WEB_SIDE_SR_WINDOW,
    FIELD_WEB_SIDE_SR_EARLY,
    FIELD_WEB_SIDE_SR_MISSED,
    FIELD_WEB_SIDE_SR_DISPUTE,
    FIELD_WEB_SIDE_SR_REFUSED,
    FIELD_WEB_SIDE_SR_REFUSED_LOSS,
    FIELD_WEB_SIDE_SR_NEW_TERMS,
    FIELD_WEB_SIDE_SR_REPAID,
    FIELD_WEB_SIDE_SA_BOOKED,
    FIELD_WEB_SIDE_SA_CHECK,
    FIELD_WEB_SIDE_SA_CONFIRMED,
    FIELD_WEB_SIDE_SA_MISSED,
    FIELD_WEB_SIDE_SA_DISPUTE,
    FIELD_WEB_SIDE_SA_REFUSED,
    FIELD_WEB_SIDE_SA_REBOOKED,
    FIELD_WEB_SIDE_CE_EARLY,
    FIELD_WEB_SIDE_CE_FULL,
    FIELD_WEB_SIDE_CE_MISSED,
    FIELD_WEB_SIDE_CE_REBOOKED,
    FIELD_WEB_SIDE_HD_FULL,
    FIELD_WEB_SIDE_HD_TOOLS,
    FIELD_WEB_SIDE_HD_MEDICAL,
    FIELD_WEB_SIDE_HD_ROUTE,
    FIELD_WEB_SIDE_HD_REBOOKED,
    FIELD_WEB_SIDE_RUBICON_EARLY,
    FIELD_WEB_SIDE_RUBICON_FULL,
    FIELD_WEB_SIDE_RUBICON_REPAID
};

enum FieldWebSideChoice { FIELD_WEB_SIDE_AGREE, FIELD_WEB_SIDE_TRADE };

struct FieldWebSideEvent {
    uint8_t id;
    uint8_t status;
    uint16_t day;
    uint8_t sector;
    uint8_t alternate_sector;
};

static inline bool field_web_expanded_route_pending(uint8_t status)
{
    return (status >= FIELD_WEB_SIDE_REBUILD_OFFER && status <= FIELD_WEB_SIDE_WITHHELD) ||
        status == FIELD_WEB_SIDE_EXPANDED_DEPARTURE;
}

static inline bool field_web_side_pair(uint8_t id, uint8_t status)
{
    if (id == FIELD_WEB_SIDE_TRACONA_EXPANDED) return field_web_expanded_route_pending(status);
    if (id == FIELD_WEB_SIDE_VENGEANCE) return status == FIELD_WEB_SIDE_TRADE_OFFER;
    if (id == FIELD_WEB_SIDE_DEIDRANNA_LIVES) return status == FIELD_WEB_SIDE_TRADE_OFFER;
    if (id == FIELD_WEB_SIDE_ARULCO_VACATIONS) return status == FIELD_WEB_SIDE_TRADE_OFFER;
    if (id == FIELD_WEB_SIDE_AIMNAS)
        return status == FIELD_WEB_SIDE_REBUILD_OFFER || status == FIELD_WEB_SIDE_TRADE_OFFER ||
            status == FIELD_WEB_SIDE_WITHHELD || status == FIELD_WEB_SIDE_AIMNAS_DISPATCH ||
            status == FIELD_WEB_SIDE_AIMNAS_RETURN;
    if (id == FIELD_WEB_SIDE_AFS) return status == FIELD_WEB_SIDE_TRADE_OFFER;
    if (id == FIELD_WEB_SIDE_RENEGADE) return status == FIELD_WEB_SIDE_TRADE_OFFER;
    if (id == FIELD_WEB_SIDE_FIGHT_FOR_FREEDOM)
        return status == FIELD_WEB_SIDE_REBUILD_OFFER || status == FIELD_WEB_SIDE_FFF_DISPATCH;
    if (id == FIELD_WEB_SIDE_SAN_AMARO) return status == FIELD_WEB_SIDE_TRADE_OFFER;
    if (id == FIELD_WEB_SIDE_WILDFIRE)
        return status == FIELD_WEB_SIDE_TRADE_OFFER || status == FIELD_WEB_SIDE_WILDFIRE_SHORT ||
            status == FIELD_WEB_SIDE_WITHHELD;
    return id == FIELD_WEB_SIDE_BACK_TO_BUSINESS &&
        (status == FIELD_WEB_SIDE_REBUILD_OFFER || status == FIELD_WEB_SIDE_B2B_DISPATCH);
}

static inline struct FieldWebSideEvent field_web_side_load(const uint8_t *bytes)
{
    struct FieldWebSideEvent result = {0, 0, 0, 0, 0};
    /* A separate tag identifies each event with a variable surface sector.
       The second byte can then represent all sectors, including A1. */
    if (bytes[0] >= 0xe8 && bytes[0] <= 0xfe) {
        const uint8_t status = bytes[2];
        static const struct { uint8_t id, first, last; } tagged[] = {
            {FIELD_WEB_SIDE_NIGHT_OPS, FIELD_WEB_SIDE_NIGHT_RELAY, FIELD_WEB_SIDE_NIGHT_MISSED},
            {FIELD_WEB_SIDE_BIOHAZARD, FIELD_WEB_SIDE_BIOHAZARD_RESERVED, FIELD_WEB_SIDE_BIOHAZARD_REOPENED},
            {FIELD_WEB_SIDE_TRACONA, FIELD_WEB_SIDE_TRACONA_MORNING, FIELD_WEB_SIDE_TRACONA_FILED},
            {FIELD_WEB_SIDE_TRACONA_EXPANDED, FIELD_WEB_SIDE_EXPANDED_MAIN, FIELD_WEB_SIDE_EXPANDED_RESTORED},
            {FIELD_WEB_SIDE_BACK_TO_BUSINESS, FIELD_WEB_SIDE_B2B_DISPATCH, FIELD_WEB_SIDE_B2B_PROOF},
            {FIELD_WEB_SIDE_SHADY_JOB, FIELD_WEB_SIDE_SHADY_STANDARD, FIELD_WEB_SIDE_SHADY_MISSED},
            {FIELD_WEB_SIDE_SIERRA_GORDA, FIELD_WEB_SIDE_SIERRA_PICKUP, FIELD_WEB_SIDE_SIERRA_MISSED},
            {FIELD_WEB_SIDE_SOG69, FIELD_WEB_SIDE_SOG_RESERVED, FIELD_WEB_SIDE_SOG_MISSED},
            {FIELD_WEB_SIDE_URBAN_CHAOS, FIELD_WEB_SIDE_URBAN_SHARED, FIELD_WEB_SIDE_URBAN_REOPENED},
            {FIELD_WEB_SIDE_VENGEANCE, FIELD_WEB_SIDE_VENGEANCE_BOOKED, FIELD_WEB_SIDE_VENGEANCE_REOPENED},
            {FIELD_WEB_SIDE_WILDFIRE, FIELD_WEB_SIDE_WILDFIRE_BOOKED, FIELD_WEB_SIDE_WILDFIRE_REOPENED},
            {FIELD_WEB_SIDE_DEIDRANNA_LIVES, FIELD_WEB_SIDE_DL_BOOKED, FIELD_WEB_SIDE_DL_RETRACTED_LOSS},
            {FIELD_WEB_SIDE_ARULCO_VACATIONS, FIELD_WEB_SIDE_AV_BOOKED, FIELD_WEB_SIDE_AV_REFUSED},
            {FIELD_WEB_SIDE_AIMNAS, FIELD_WEB_SIDE_AIMNAS_LOCAL_OFFER, FIELD_WEB_SIDE_AIMNAS_REOPENED},
            {FIELD_WEB_SIDE_AFS, FIELD_WEB_SIDE_AFS_LOCAL_OFFER, FIELD_WEB_SIDE_AFS_REOPENED},
            {FIELD_WEB_SIDE_RENEGADE, FIELD_WEB_SIDE_RR_INTRODUCTION, FIELD_WEB_SIDE_RR_REFUSED_LOSS},
            {FIELD_WEB_SIDE_BLOODY_GROUNDS, FIELD_WEB_SIDE_BG_BOOKED, FIELD_WEB_SIDE_BG_REFUSED_LOSS},
            {FIELD_WEB_SIDE_FIGHT_FOR_FREEDOM, FIELD_WEB_SIDE_FFF_DISPATCH, FIELD_WEB_SIDE_FFF_REOPENED},
            {FIELD_WEB_SIDE_SWEET_REVENGE, FIELD_WEB_SIDE_SR_WINDOW, FIELD_WEB_SIDE_SR_REPAID},
            {FIELD_WEB_SIDE_SAN_AMARO, FIELD_WEB_SIDE_SA_BOOKED, FIELD_WEB_SIDE_SA_REBOOKED},
            {FIELD_WEB_SIDE_CRITICAL_EDGE, FIELD_WEB_SIDE_CE_EARLY, FIELD_WEB_SIDE_CE_REBOOKED},
            {FIELD_WEB_SIDE_HARD_TO_DIE, FIELD_WEB_SIDE_HD_FULL, FIELD_WEB_SIDE_HD_REBOOKED},
            {FIELD_WEB_SIDE_RUBICON, FIELD_WEB_SIDE_RUBICON_EARLY, FIELD_WEB_SIDE_RUBICON_REPAID},
        };
        const unsigned slot = bytes[0] - 0xe8;
        if (!status || (status > FIELD_WEB_SIDE_WITHHELD &&
            status != FIELD_WEB_SIDE_SETTLED && status != FIELD_WEB_SIDE_DECLINED &&
            (status < tagged[slot].first || status > tagged[slot].last)))
            return result;
        const bool pair = field_web_side_pair(tagged[slot].id, status);
        const bool same_stop = (tagged[slot].id == FIELD_WEB_SIDE_AIMNAS && status != FIELD_WEB_SIDE_TRADE_OFFER) ||
            tagged[slot].id == FIELD_WEB_SIDE_RENEGADE || tagged[slot].id == FIELD_WEB_SIDE_SAN_AMARO ||
            (tagged[slot].id == FIELD_WEB_SIDE_FIGHT_FOR_FREEDOM && status == FIELD_WEB_SIDE_REBUILD_OFFER);
        if (pair && (bytes[4] || (!same_stop && bytes[3] == bytes[1]))) return result;
        result.id = tagged[slot].id;
        result.sector = bytes[1];
        result.status = status;
        if (pair) result.alternate_sector = bytes[3];
        else result.day = (uint16_t)(bytes[3] | (uint16_t)bytes[4] << 8);
        return result;
    }
    if (bytes[0] != 0xe7 || !bytes[2]) return result;
    const uint8_t status = bytes[2];
    switch (bytes[1]) {
    case FIELD_WEB_SIDE_METAVIRA:
        if (status > FIELD_WEB_SIDE_DECLINED) return result;
        break;
    case FIELD_WEB_SIDE_LEGION:
        if (status > FIELD_WEB_SIDE_LEGION_MISSED) return result;
        break;
    case FIELD_WEB_SIDE_OMERTA:
        if (status > FIELD_WEB_SIDE_WITHHELD && status != FIELD_WEB_SIDE_SETTLED &&
            status != FIELD_WEB_SIDE_DECLINED &&
            (status < FIELD_WEB_SIDE_OMERTA_CACHE || status > FIELD_WEB_SIDE_OMERTA_MISSED)) return result;
        break;
    case FIELD_WEB_SIDE_DRASSEN:
        if (status > FIELD_WEB_SIDE_WITHHELD && status != FIELD_WEB_SIDE_SETTLED &&
            status != FIELD_WEB_SIDE_DECLINED &&
            (status < FIELD_WEB_SIDE_DRASSEN_RESERVED || status > FIELD_WEB_SIDE_DRASSEN_MISSED)) return result;
        break;
    default: return result;
    }
    result.id = bytes[1];
    result.status = bytes[2];
    result.day = (uint16_t)(bytes[3] | (uint16_t)bytes[4] << 8);
    return result;
}

static inline void field_web_side_save(uint8_t *bytes, struct FieldWebSideEvent event)
{
    const uint8_t tag = event.id == FIELD_WEB_SIDE_NIGHT_OPS ? 0xe8 :
                        event.id == FIELD_WEB_SIDE_BIOHAZARD ? 0xe9 :
                        event.id == FIELD_WEB_SIDE_TRACONA ? 0xea :
                        event.id == FIELD_WEB_SIDE_TRACONA_EXPANDED ? 0xeb :
                        event.id == FIELD_WEB_SIDE_BACK_TO_BUSINESS ? 0xec :
                        event.id == FIELD_WEB_SIDE_SHADY_JOB ? 0xed :
                        event.id == FIELD_WEB_SIDE_SIERRA_GORDA ? 0xee :
                        event.id == FIELD_WEB_SIDE_SOG69 ? 0xef :
                        event.id == FIELD_WEB_SIDE_URBAN_CHAOS ? 0xf0 :
                        event.id == FIELD_WEB_SIDE_VENGEANCE ? 0xf1 :
                        event.id == FIELD_WEB_SIDE_WILDFIRE ? 0xf2 :
                        event.id == FIELD_WEB_SIDE_DEIDRANNA_LIVES ? 0xf3 :
                        event.id == FIELD_WEB_SIDE_ARULCO_VACATIONS ? 0xf4 :
                        event.id == FIELD_WEB_SIDE_AIMNAS ? 0xf5 :
                        event.id == FIELD_WEB_SIDE_AFS ? 0xf6 :
                        event.id == FIELD_WEB_SIDE_RENEGADE ? 0xf7 :
                        event.id == FIELD_WEB_SIDE_BLOODY_GROUNDS ? 0xf8 :
                        event.id == FIELD_WEB_SIDE_FIGHT_FOR_FREEDOM ? 0xf9 :
                        event.id == FIELD_WEB_SIDE_SWEET_REVENGE ? 0xfa :
                        event.id == FIELD_WEB_SIDE_SAN_AMARO ? 0xfb :
                        event.id == FIELD_WEB_SIDE_CRITICAL_EDGE ? 0xfc :
                        event.id == FIELD_WEB_SIDE_HARD_TO_DIE ? 0xfd :
                        event.id == FIELD_WEB_SIDE_RUBICON ? 0xfe : event.id ? 0xe7 : 0;
    bytes[0] = tag;
    bytes[1] = tag >= 0xe8 ? event.sector : event.id;
    bytes[2] = event.status;
    /* A pending choice occupies the date bytes with its second known sector.
       Once travel is booked, the same bytes store the first available day.
       A completed Bloody Grounds recovery uses them for the two receipt counts. */
    const bool pair = field_web_side_pair(event.id, event.status);
    bytes[3] = pair ? event.alternate_sector : (uint8_t)event.day;
    bytes[4] = pair ? 0 : (uint8_t)(event.day >> 8);
}

static inline struct FieldWebSideEvent field_web_side_offer(uint8_t id, bool known, enum FieldWebConductMode mode)
{
    struct FieldWebSideEvent event = {0, 0, 0, 0, 0};
    if (!known || (id != FIELD_WEB_SIDE_METAVIRA && id != FIELD_WEB_SIDE_LEGION &&
                   id != FIELD_WEB_SIDE_NIGHT_OPS && id != FIELD_WEB_SIDE_OMERTA &&
                   id != FIELD_WEB_SIDE_DRASSEN && id != FIELD_WEB_SIDE_BIOHAZARD &&
                   id != FIELD_WEB_SIDE_TRACONA && id != FIELD_WEB_SIDE_TRACONA_EXPANDED &&
                   id != FIELD_WEB_SIDE_BACK_TO_BUSINESS && id != FIELD_WEB_SIDE_SHADY_JOB &&
                   id != FIELD_WEB_SIDE_SIERRA_GORDA && id != FIELD_WEB_SIDE_SOG69 &&
                   id != FIELD_WEB_SIDE_URBAN_CHAOS && id != FIELD_WEB_SIDE_VENGEANCE &&
                   id != FIELD_WEB_SIDE_WILDFIRE && id != FIELD_WEB_SIDE_DEIDRANNA_LIVES &&
                   id != FIELD_WEB_SIDE_ARULCO_VACATIONS && id != FIELD_WEB_SIDE_AIMNAS &&
                   id != FIELD_WEB_SIDE_AFS && id != FIELD_WEB_SIDE_RENEGADE &&
                   id != FIELD_WEB_SIDE_BLOODY_GROUNDS && id != FIELD_WEB_SIDE_FIGHT_FOR_FREEDOM &&
                   id != FIELD_WEB_SIDE_SWEET_REVENGE && id != FIELD_WEB_SIDE_SAN_AMARO &&
                   id != FIELD_WEB_SIDE_CRITICAL_EDGE && id != FIELD_WEB_SIDE_HARD_TO_DIE &&
                   id != FIELD_WEB_SIDE_RUBICON)) return event;
    switch (mode) {
    case FIELD_WEB_CONDUCT_PROFESSIONAL: event.status = FIELD_WEB_SIDE_REBUILD_OFFER; break;
    case FIELD_WEB_CONDUCT_UNPREDICTABLE: event.status = FIELD_WEB_SIDE_TRADE_OFFER; break;
    case FIELD_WEB_CONDUCT_RUTHLESS: event.status = FIELD_WEB_SIDE_WITHHELD; break;
    default: return event;
    }
    event.id = id;
    return event;
}

static inline bool field_web_metavira_choose(struct FieldWebSideEvent *event,
                                             enum FieldWebSideChoice choice, uint32_t day)
{
    if (event->id != FIELD_WEB_SIDE_METAVIRA || day == 0 || day >= UINT16_MAX)
        return false;
    switch (event->status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER:
        if (choice != FIELD_WEB_SIDE_AGREE) return false;
        event->status = FIELD_WEB_SIDE_REBUILD_WAIT;
        event->day = (uint16_t)day;
        return true;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        if (choice == FIELD_WEB_SIDE_TRADE) {
            event->status = FIELD_WEB_SIDE_MEDICAL_TRADE;
            event->day = (uint16_t)day;
        } else if (choice == FIELD_WEB_SIDE_AGREE) {
            event->status = FIELD_WEB_SIDE_MEDICAL_WAIT;
            event->day = (uint16_t)(day + 1);
        } else {
            return false;
        }
        return true;
    case FIELD_WEB_SIDE_WITHHELD:
        if (choice != FIELD_WEB_SIDE_AGREE) return false;
        event->status = FIELD_WEB_SIDE_AID_WAIT;
        event->day = (uint16_t)(day + 1);
        return true;
    default:
        return false;
    }
}

static inline bool field_web_side_decline(struct FieldWebSideEvent *event)
{
    if (!event->id || !event->status || event->status == FIELD_WEB_SIDE_SETTLED ||
        event->status == FIELD_WEB_SIDE_DECLINED || event->status == FIELD_WEB_SIDE_LEGION_MISSED ||
        event->status == FIELD_WEB_SIDE_NIGHT_MISSED || event->status == FIELD_WEB_SIDE_OMERTA_MISSED ||
        event->status == FIELD_WEB_SIDE_DRASSEN_MISSED || event->status == FIELD_WEB_SIDE_TRACONA_FILED ||
        event->status == FIELD_WEB_SIDE_SHADY_WITHDRAWN || event->status == FIELD_WEB_SIDE_SHADY_MISSED ||
        event->status == FIELD_WEB_SIDE_SIERRA_MISSED ||
        event->status == FIELD_WEB_SIDE_SOG_REFUSED || event->status == FIELD_WEB_SIDE_SOG_MISSED ||
        event->status == FIELD_WEB_SIDE_URBAN_RETURN || event->status == FIELD_WEB_SIDE_URBAN_REOPENED ||
        event->status == FIELD_WEB_SIDE_WILDFIRE_REOPENED || event->status == FIELD_WEB_SIDE_AIMNAS_REOPENED ||
        event->status == FIELD_WEB_SIDE_AFS_REOPENED ||
        (event->id == FIELD_WEB_SIDE_RENEGADE &&
            (event->status == FIELD_WEB_SIDE_WITHHELD || event->status >= FIELD_WEB_SIDE_RR_DISPUTE)) ||
        (event->id == FIELD_WEB_SIDE_BLOODY_GROUNDS &&
            (event->status == FIELD_WEB_SIDE_WITHHELD || event->status >= FIELD_WEB_SIDE_BG_DISPUTE)) ||
        (event->id == FIELD_WEB_SIDE_FIGHT_FOR_FREEDOM &&
            (event->status == FIELD_WEB_SIDE_WITHHELD || event->status == FIELD_WEB_SIDE_FFF_TRANSPORT ||
             event->status >= FIELD_WEB_SIDE_FFF_DISPUTE)) ||
        (event->id == FIELD_WEB_SIDE_SWEET_REVENGE &&
            (event->status == FIELD_WEB_SIDE_WITHHELD ||
             (event->status >= FIELD_WEB_SIDE_SR_MISSED && event->status <= FIELD_WEB_SIDE_SR_REFUSED_LOSS))) ||
        (event->id == FIELD_WEB_SIDE_SAN_AMARO &&
            (event->status == FIELD_WEB_SIDE_WITHHELD || event->status == FIELD_WEB_SIDE_SA_DISPUTE ||
             event->status == FIELD_WEB_SIDE_SA_REFUSED)) ||
        (event->id == FIELD_WEB_SIDE_RUBICON && event->status == FIELD_WEB_SIDE_RUBICON_REPAID) ||
        (event->id == FIELD_WEB_SIDE_ARULCO_VACATIONS &&
            (event->status == FIELD_WEB_SIDE_WITHHELD || event->status == FIELD_WEB_SIDE_AV_REFUSED)) ||
        (event->status >= FIELD_WEB_SIDE_DL_PUBLISHED && event->status <= FIELD_WEB_SIDE_DL_RETRACTED_LOSS))
        return false;
    event->status = FIELD_WEB_SIDE_DECLINED;
    event->day = 0;
    return true;
}

static inline bool field_web_side_due(struct FieldWebSideEvent event, uint32_t day)
{
    return event.status >= FIELD_WEB_SIDE_REBUILD_WAIT &&
        event.status <= FIELD_WEB_SIDE_AID_WAIT && event.day && day >= event.day;
}

static inline bool field_web_metavira_complete(struct FieldWebSideEvent *event, uint32_t day)
{
    if (event->id != FIELD_WEB_SIDE_METAVIRA || !field_web_side_due(*event, day))
        return false;
    if (event->status == FIELD_WEB_SIDE_AID_WAIT) {
        if (day >= UINT16_MAX) return false;
        event->status = FIELD_WEB_SIDE_REBUILD_WAIT;
        event->day = (uint16_t)(day + 1);
    } else {
        event->status = FIELD_WEB_SIDE_SETTLED;
        event->day = 0;
    }
    return true;
}

static inline bool field_web_side_choose(struct FieldWebSideEvent *event,
                                         enum FieldWebSideChoice choice, uint32_t day)
{
    if (event->id == FIELD_WEB_SIDE_METAVIRA)
        return field_web_metavira_choose(event, choice, day);
    if (event->id != FIELD_WEB_SIDE_LEGION || day == 0 || day >= UINT16_MAX)
        return false;
    switch (event->status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER:
        if (choice != FIELD_WEB_SIDE_AGREE) return false;
        event->status = FIELD_WEB_SIDE_LEGION_CREW;
        event->day = (uint16_t)(day + 1);
        return true;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        if (choice != FIELD_WEB_SIDE_TRADE && choice != FIELD_WEB_SIDE_AGREE) return false;
        event->status = choice == FIELD_WEB_SIDE_TRADE ? FIELD_WEB_SIDE_REBUILD_WAIT : FIELD_WEB_SIDE_MEDICAL_WAIT;
        event->day = (uint16_t)(day + (choice == FIELD_WEB_SIDE_AGREE));
        return true;
    case FIELD_WEB_SIDE_WITHHELD:
        if (choice != FIELD_WEB_SIDE_AGREE || day >= UINT16_MAX - 1) return false;
        event->status = FIELD_WEB_SIDE_LEGION_WINDOW;
        event->day = (uint16_t)(day + 2);
        return true;
    default:
        return false;
    }
}

static inline bool field_web_confirmed_victory(bool won, unsigned level, unsigned participants, uint32_t ended)
{
    return won && level == 0 && participants > 0 && ended > 0;
}

static inline bool field_web_biohazard_incident(unsigned wounds, unsigned level,
                                               unsigned participants, uint32_t ended)
{
    return wounds > 0 && level == 0 && participants > 0 && ended > 0;
}

static inline bool field_web_tracona_report(unsigned level, unsigned participants, uint32_t reported)
{
    return level == 0 && participants > 0 && reported > 0;
}

static inline bool field_web_night_incident(bool won, bool known_secure, unsigned level,
                                           unsigned participants, uint32_t ended)
{
    const unsigned hour = (ended / 3600u) % 24u;
    return field_web_confirmed_victory(won, level, participants, ended) && known_secure &&
        (hour < FIELD_WEB_NIGHT_DAWN || hour >= FIELD_WEB_NIGHT_DUSK);
}

static inline bool field_web_omerta_accept(struct FieldWebSideEvent *event,
                                          enum FieldWebSideChoice choice, uint32_t day)
{
    if (choice != FIELD_WEB_SIDE_AGREE || !day || day >= UINT16_MAX - 1) return false;
    switch (event->status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER: event->status = FIELD_WEB_SIDE_OMERTA_CACHE; break;
    case FIELD_WEB_SIDE_TRADE_OFFER: event->status = FIELD_WEB_SIDE_OMERTA_REPORT; ++day; break;
    case FIELD_WEB_SIDE_WITHHELD: event->status = FIELD_WEB_SIDE_OMERTA_APOLOGY; day += 2; break;
    default: return false;
    }
    event->day = (uint16_t)day;
    return true;
}

static inline bool field_web_drassen_accept(struct FieldWebSideEvent *event,
                                           enum FieldWebSideChoice choice, uint32_t day)
{
    if (!day || day >= UINT16_MAX || (choice != FIELD_WEB_SIDE_AGREE && choice != FIELD_WEB_SIDE_TRADE))
        return false;
    if (choice == FIELD_WEB_SIDE_TRADE && event->status != FIELD_WEB_SIDE_TRADE_OFFER) return false;
    switch (event->status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER:
        event->status = FIELD_WEB_SIDE_DRASSEN_RESERVED;
        break;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        event->status = choice == FIELD_WEB_SIDE_TRADE ? FIELD_WEB_SIDE_DRASSEN_EARLY : FIELD_WEB_SIDE_DRASSEN_FULL;
        day += choice == FIELD_WEB_SIDE_AGREE;
        break;
    case FIELD_WEB_SIDE_WITHHELD:
        event->status = FIELD_WEB_SIDE_DRASSEN_WINDOW;
        ++day;
        break;
    default: return false;
    }
    event->day = (uint16_t)day;
    return true;
}

static inline unsigned field_web_drassen_kits(uint8_t status)
{
    switch (status) {
    case FIELD_WEB_SIDE_DRASSEN_RESERVED: return 3;
    case FIELD_WEB_SIDE_DRASSEN_FULL: return 2;
    case FIELD_WEB_SIDE_DRASSEN_EARLY:
    case FIELD_WEB_SIDE_DRASSEN_WINDOW: return 1;
    default: return 0;
    }
}

static inline bool field_web_biohazard_accept(struct FieldWebSideEvent *event,
                                             enum FieldWebSideChoice choice, uint32_t day)
{
    if (!day || day >= UINT16_MAX || (choice != FIELD_WEB_SIDE_AGREE && choice != FIELD_WEB_SIDE_TRADE))
        return false;
    if (choice == FIELD_WEB_SIDE_TRADE && event->status != FIELD_WEB_SIDE_TRADE_OFFER) return false;
    switch (event->status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER: event->status = FIELD_WEB_SIDE_BIOHAZARD_RESERVED; break;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        event->status = choice == FIELD_WEB_SIDE_TRADE ? FIELD_WEB_SIDE_BIOHAZARD_EARLY : FIELD_WEB_SIDE_BIOHAZARD_FULL;
        day += choice == FIELD_WEB_SIDE_AGREE;
        break;
    case FIELD_WEB_SIDE_WITHHELD: event->status = FIELD_WEB_SIDE_BIOHAZARD_AID; break;
    default: return false;
    }
    event->day = (uint16_t)day;
    return true;
}

static inline bool field_web_expanded_accept(struct FieldWebSideEvent *event,
                                            enum FieldWebSideChoice choice, uint32_t day)
{
    if (!day || day >= UINT16_MAX || event->sector == event->alternate_sector ||
        (choice != FIELD_WEB_SIDE_AGREE && choice != FIELD_WEB_SIDE_TRADE)) return false;
    if (choice == FIELD_WEB_SIDE_TRADE && event->status != FIELD_WEB_SIDE_TRADE_OFFER) return false;
    switch (event->status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER:
        event->status = FIELD_WEB_SIDE_EXPANDED_MAIN;
        ++day;
        break;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        event->status = FIELD_WEB_SIDE_EXPANDED_NEAR;
        if (choice == FIELD_WEB_SIDE_TRADE) {
            event->status = FIELD_WEB_SIDE_EXPANDED_FORWARD;
            event->sector = event->alternate_sector;
            ++day;
        }
        break;
    case FIELD_WEB_SIDE_WITHHELD:
        event->status = FIELD_WEB_SIDE_EXPANDED_DEPARTURE;
        return true;
    default: return false;
    }
    event->day = (uint16_t)day;
    event->alternate_sector = 0;
    return true;
}

static inline bool field_web_sierra_accept(struct FieldWebSideEvent *event, enum FieldWebSideChoice choice,
                                            uint32_t day)
{
    if (!day || day >= UINT16_MAX || (choice != FIELD_WEB_SIDE_AGREE && choice != FIELD_WEB_SIDE_TRADE))
        return false;
    switch (event->status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER:
        if (choice != FIELD_WEB_SIDE_AGREE) return false;
        event->status = FIELD_WEB_SIDE_SIERRA_PICKUP;
        event->day = (uint16_t)(day + 1);
        return true;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        if (choice == FIELD_WEB_SIDE_TRADE && day >= UINT16_MAX - 1) return false;
        event->status = choice == FIELD_WEB_SIDE_AGREE ? FIELD_WEB_SIDE_SIERRA_CALLBACK : FIELD_WEB_SIDE_SIERRA_SWAP;
        event->day = (uint16_t)(day + (choice == FIELD_WEB_SIDE_AGREE ? 1 : 2));
        return true;
    case FIELD_WEB_SIDE_WITHHELD:
        if (choice != FIELD_WEB_SIDE_AGREE) return false;
        event->status = FIELD_WEB_SIDE_SIERRA_AID;
        event->day = (uint16_t)day;
        return true;
    default: return false;
    }
}

static inline bool field_web_urban_accept(struct FieldWebSideEvent *event,
                                          enum FieldWebSideChoice choice, uint32_t day)
{
    if (!day || day >= UINT16_MAX) return false;
    switch (event->status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER:
        if (choice != FIELD_WEB_SIDE_AGREE) return false;
        event->status = FIELD_WEB_SIDE_URBAN_SHARED;
        event->day = (uint16_t)(day + 1);
        return true;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        if (choice == FIELD_WEB_SIDE_AGREE) event->status = FIELD_WEB_SIDE_URBAN_TOOLS;
        else if (choice == FIELD_WEB_SIDE_TRADE) event->status = FIELD_WEB_SIDE_URBAN_MEDICAL;
        else return false;
        break;
    case FIELD_WEB_SIDE_WITHHELD:
        if (choice != FIELD_WEB_SIDE_AGREE) return false;
        event->status = FIELD_WEB_SIDE_URBAN_SERVICE;
        break;
    default: return false;
    }
    event->day = (uint16_t)day;
    return true;
}

static inline bool field_web_vengeance_accept(struct FieldWebSideEvent *event,
                                              enum FieldWebSideChoice choice, uint32_t day)
{
    if (!day || day >= UINT16_MAX) return false;
    if (event->status == FIELD_WEB_SIDE_REBUILD_OFFER && choice == FIELD_WEB_SIDE_AGREE) {
        event->status = FIELD_WEB_SIDE_VENGEANCE_BOOKED;
    } else if (event->status == FIELD_WEB_SIDE_TRADE_OFFER && event->sector != event->alternate_sector) {
        if (choice == FIELD_WEB_SIDE_AGREE) event->status = FIELD_WEB_SIDE_VENGEANCE_CHECK_NEAR;
        else if (choice == FIELD_WEB_SIDE_TRADE) {
            event->status = FIELD_WEB_SIDE_VENGEANCE_CHECK_BENCH;
            event->sector = event->alternate_sector;
        } else return false;
    } else return false;
    event->alternate_sector = 0;
    event->day = (uint16_t)(day + (event->status != FIELD_WEB_SIDE_VENGEANCE_CHECK_NEAR));
    return true;
}

static inline bool field_web_vengeance_reply(struct FieldWebSideEvent *event, int tone, uint32_t day)
{
    if (event->id != FIELD_WEB_SIDE_VENGEANCE || event->status != FIELD_WEB_SIDE_WITHHELD ||
        (tone != FIELD_WEB_CONDUCT_PLAIN && tone != FIELD_WEB_CONDUCT_KIND) ||
        !day || day >= UINT16_MAX) return false;
    event->status = FIELD_WEB_SIDE_VENGEANCE_REOPENED;
    event->day = (uint16_t)(day + 1);
    return true;
}

static inline bool field_web_wildfire_accept(struct FieldWebSideEvent *event,
                                             enum FieldWebSideChoice choice, uint32_t day)
{
    if (!day || day >= UINT16_MAX ||
        (field_web_side_pair(event->id, event->status) && event->sector == event->alternate_sector)) return false;
    switch (event->status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER:
        if (choice != FIELD_WEB_SIDE_AGREE) return false;
        event->status = FIELD_WEB_SIDE_WILDFIRE_BOOKED;
        ++day;
        break;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        if (choice != FIELD_WEB_SIDE_AGREE) return false;
        event->status = FIELD_WEB_SIDE_WILDFIRE_SHORT;
        return true;
    case FIELD_WEB_SIDE_WILDFIRE_SHORT:
        if (choice == FIELD_WEB_SIDE_AGREE) event->status = FIELD_WEB_SIDE_WILDFIRE_SMALL;
        else if (choice == FIELD_WEB_SIDE_TRADE) {
            event->status = FIELD_WEB_SIDE_WILDFIRE_REMAINING;
            event->sector = event->alternate_sector;
            ++day;
        } else return false;
        break;
    case FIELD_WEB_SIDE_WITHHELD:
        if (choice != FIELD_WEB_SIDE_AGREE) return false;
        event->status = FIELD_WEB_SIDE_WILDFIRE_DONATE;
        event->sector = event->alternate_sector;
        break;
    default: return false;
    }
    event->alternate_sector = 0;
    event->day = (uint16_t)day;
    return true;
}

static inline bool field_web_dl_retractable(uint8_t status)
{
    return status == FIELD_WEB_SIDE_REBUILD_OFFER || status == FIELD_WEB_SIDE_TRADE_OFFER ||
        (status >= FIELD_WEB_SIDE_DL_BOOKED && status <= FIELD_WEB_SIDE_DL_PUBLISHED);
}

static inline bool field_web_dl_accept(struct FieldWebSideEvent *event,
                                        enum FieldWebSideChoice choice, uint32_t day)
{
    if (!day || day >= UINT16_MAX) return false;
    switch (event->status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER:
        if (choice != FIELD_WEB_SIDE_AGREE) return false;
        event->status = FIELD_WEB_SIDE_DL_BOOKED;
        event->day = (uint16_t)(day + 1);
        return true;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        if (choice != FIELD_WEB_SIDE_AGREE || event->sector == event->alternate_sector) return false;
        event->status = FIELD_WEB_SIDE_DL_VERIFY;
        event->sector = event->alternate_sector;
        event->alternate_sector = 0;
        return true;
    case FIELD_WEB_SIDE_DL_VERIFY:
        if (choice != FIELD_WEB_SIDE_AGREE) return false;
        event->status = FIELD_WEB_SIDE_DL_DRAFT;
        return true;
    case FIELD_WEB_SIDE_DL_DRAFT:
        if (choice != FIELD_WEB_SIDE_TRADE) return false;
        event->status = FIELD_WEB_SIDE_DL_VERIFY;
        return true;
    default: return false;
    }
}

static inline bool field_web_av_accept(struct FieldWebSideEvent *event, enum FieldWebSideChoice choice, uint32_t day)
{
    if (!day || day > UINT16_MAX) return false;
    if (event->status == FIELD_WEB_SIDE_REBUILD_OFFER) {
        if (choice != FIELD_WEB_SIDE_AGREE || day == UINT16_MAX) return false;
        event->status = FIELD_WEB_SIDE_AV_BOOKED;
        event->day = (uint16_t)(day + 1);
        return true;
    }
    if (event->status != FIELD_WEB_SIDE_TRADE_OFFER || event->sector == event->alternate_sector) return false;
    if (choice == FIELD_WEB_SIDE_AGREE) event->status = FIELD_WEB_SIDE_AV_TOOLS;
    else if (choice == FIELD_WEB_SIDE_TRADE) {
        event->status = FIELD_WEB_SIDE_AV_PROVISIONS;
        event->sector = event->alternate_sector;
    } else return false;
    event->alternate_sector = 0;
    event->day = (uint16_t)day;
    return true;
}

static inline bool field_web_aimnas_accept(struct FieldWebSideEvent *event, enum FieldWebSideChoice choice, uint32_t day)
{
    if (!day || day >= UINT16_MAX) return false;
    switch (event->status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER:
        if (choice != FIELD_WEB_SIDE_AGREE) return false;
        event->status = FIELD_WEB_SIDE_AIMNAS_DISPATCH;
        return true;
    case FIELD_WEB_SIDE_WITHHELD:
        if (choice != FIELD_WEB_SIDE_AGREE) return false;
        event->status = FIELD_WEB_SIDE_AIMNAS_RETURN;
        return true;
    case FIELD_WEB_SIDE_AIMNAS_LOCAL_OFFER:
        if (choice != FIELD_WEB_SIDE_AGREE) return false;
        break;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        if (event->sector == event->alternate_sector) return false;
        if (choice == FIELD_WEB_SIDE_TRADE) {
            event->status = FIELD_WEB_SIDE_AIMNAS_FAR;
            event->sector = event->alternate_sector;
            event->alternate_sector = 0;
            event->day = (uint16_t)(day + 1);
            return true;
        }
        if (choice != FIELD_WEB_SIDE_AGREE) return false;
        break;
    default: return false;
    }
    event->status = FIELD_WEB_SIDE_AIMNAS_NEAR;
    event->alternate_sector = 0;
    event->day = (uint16_t)day;
    return true;
}

static inline bool field_web_afs_accept(struct FieldWebSideEvent *event, enum FieldWebSideChoice choice, uint32_t day)
{
    if (!day || day >= UINT16_MAX) return false;
    if (choice == FIELD_WEB_SIDE_AGREE) {
        switch (event->status) {
        case FIELD_WEB_SIDE_REBUILD_OFFER: event->status = FIELD_WEB_SIDE_AFS_INVENTORY; return true;
        case FIELD_WEB_SIDE_WITHHELD: event->status = FIELD_WEB_SIDE_AFS_WORK; return true;
        case FIELD_WEB_SIDE_TRADE_OFFER:
        case FIELD_WEB_SIDE_AFS_LOCAL_OFFER:
            event->status = FIELD_WEB_SIDE_AFS_PATCH;
            event->alternate_sector = 0;
            event->day = (uint16_t)day;
            return true;
        default: return false;
        }
    }
    if (choice != FIELD_WEB_SIDE_TRADE || event->status != FIELD_WEB_SIDE_TRADE_OFFER ||
        event->sector == event->alternate_sector) return false;
    event->status = FIELD_WEB_SIDE_AFS_REPLACE;
    event->sector = event->alternate_sector;
    event->alternate_sector = 0;
    event->day = (uint16_t)(day + 1);
    return true;
}

static inline bool field_web_afs_record_repair(struct FieldWebSideEvent *event, uint8_t sector, uint32_t day)
{
    if (event->id != FIELD_WEB_SIDE_AFS || event->status != FIELD_WEB_SIDE_AFS_WORK ||
        event->sector != sector || !day || day >= UINT16_MAX) return false;
    event->status = FIELD_WEB_SIDE_AFS_REOPENED;
    event->day = (uint16_t)(day + 1);
    return true;
}

static inline bool field_web_rr_may_withdraw(uint8_t status)
{
    return status == FIELD_WEB_SIDE_REBUILD_OFFER || status == FIELD_WEB_SIDE_TRADE_OFFER ||
        (status >= FIELD_WEB_SIDE_RR_INTRODUCTION && status <= FIELD_WEB_SIDE_RR_AID_TRADE);
}

static inline bool field_web_rr_accept(struct FieldWebSideEvent *event, enum FieldWebSideChoice choice, uint32_t day)
{
    if (!day || day >= UINT16_MAX) return false;
    if (event->status == FIELD_WEB_SIDE_REBUILD_OFFER && choice == FIELD_WEB_SIDE_AGREE) {
        event->status = FIELD_WEB_SIDE_RR_INTRODUCTION;
        return true;
    }
    if (event->status != FIELD_WEB_SIDE_TRADE_OFFER) return false;
    if (choice == FIELD_WEB_SIDE_AGREE) event->status = FIELD_WEB_SIDE_RR_TOOL_TRADE;
    else if (choice == FIELD_WEB_SIDE_TRADE) {
        event->status = FIELD_WEB_SIDE_RR_AID_TRADE;
        event->sector = event->alternate_sector;
    } else return false;
    event->alternate_sector = 0;
    event->day = (uint16_t)day;
    return true;
}

static inline bool field_web_bg_may_withdraw(uint8_t status)
{
    return status == FIELD_WEB_SIDE_REBUILD_OFFER || status == FIELD_WEB_SIDE_TRADE_OFFER ||
        (status >= FIELD_WEB_SIDE_BG_BOOKED && status <= FIELD_WEB_SIDE_BG_MEDICAL);
}

static inline bool field_web_bg_accept(struct FieldWebSideEvent *event, enum FieldWebSideChoice choice, uint32_t day)
{
    if (!day || day >= UINT16_MAX) return false;
    if (event->status == FIELD_WEB_SIDE_REBUILD_OFFER && choice == FIELD_WEB_SIDE_AGREE) {
        event->status = FIELD_WEB_SIDE_BG_BOOKED;
        event->day = (uint16_t)(day + 1);
        return true;
    }
    if (event->status != FIELD_WEB_SIDE_TRADE_OFFER) return false;
    if (choice == FIELD_WEB_SIDE_AGREE) event->status = FIELD_WEB_SIDE_BG_TOOLS;
    else if (choice == FIELD_WEB_SIDE_TRADE) event->status = FIELD_WEB_SIDE_BG_MEDICAL;
    else return false;
    event->day = (uint16_t)day;
    return true;
}

static inline bool field_web_bg_ready(struct FieldWebSideEvent event, uint32_t day)
{
    return event.id == FIELD_WEB_SIDE_BLOODY_GROUNDS && event.day && day >= event.day &&
        event.status >= FIELD_WEB_SIDE_BG_BOOKED && event.status <= FIELD_WEB_SIDE_BG_MEDICAL;
}

static inline bool field_web_bg_record_recovery(struct FieldWebSideEvent *event, uint32_t day,
                                                uint8_t tools, uint8_t medical)
{
    if (!field_web_bg_ready(*event, day) || (!tools && !medical) ||
        (tools && event->status == FIELD_WEB_SIDE_BG_MEDICAL) ||
        (medical && event->status == FIELD_WEB_SIDE_BG_TOOLS)) return false;
    event->status = FIELD_WEB_SIDE_SETTLED;
    event->day = (uint16_t)(tools | (uint16_t)medical << 8);
    return true;
}

static inline bool field_web_fff_may_withdraw(uint8_t status)
{
    return status == FIELD_WEB_SIDE_REBUILD_OFFER || status == FIELD_WEB_SIDE_TRADE_OFFER ||
        status == FIELD_WEB_SIDE_FFF_DISPATCH || status == FIELD_WEB_SIDE_FFF_TOOLS ||
        status == FIELD_WEB_SIDE_FFF_MEDICAL;
}

static inline bool field_web_fff_accept(struct FieldWebSideEvent *event, enum FieldWebSideChoice choice, uint32_t day)
{
    if (!day || day >= UINT16_MAX) return false;
    if (event->status == FIELD_WEB_SIDE_REBUILD_OFFER && choice == FIELD_WEB_SIDE_AGREE &&
        event->sector != event->alternate_sector) {
        event->status = FIELD_WEB_SIDE_FFF_DISPATCH;
        return true;
    }
    if (event->status != FIELD_WEB_SIDE_TRADE_OFFER) return false;
    if (choice == FIELD_WEB_SIDE_AGREE) event->status = FIELD_WEB_SIDE_FFF_TOOLS;
    else if (choice == FIELD_WEB_SIDE_TRADE) event->status = FIELD_WEB_SIDE_FFF_MEDICAL;
    else return false;
    event->day = (uint16_t)day;
    return true;
}

static inline bool field_web_fff_reopen(struct FieldWebSideEvent *event, uint8_t sector, uint32_t day)
{
    if (event->id != FIELD_WEB_SIDE_FIGHT_FOR_FREEDOM || event->sector != sector || !day || day >= UINT16_MAX ||
        (event->status != FIELD_WEB_SIDE_FFF_REFUSED && event->status != FIELD_WEB_SIDE_FFF_REFUSED_LOSS)) return false;
    event->status = FIELD_WEB_SIDE_FFF_REOPENED;
    event->day = (uint16_t)(day + 1);
    return true;
}

static inline bool field_web_sr_may_withdraw(uint8_t status)
{
    return status == FIELD_WEB_SIDE_REBUILD_OFFER || status == FIELD_WEB_SIDE_TRADE_OFFER ||
        status == FIELD_WEB_SIDE_SR_WINDOW || status == FIELD_WEB_SIDE_SR_EARLY;
}

static inline bool field_web_sr_needs_terms(uint8_t status)
{
    return status == FIELD_WEB_SIDE_SR_MISSED || status == FIELD_WEB_SIDE_SR_REFUSED ||
        status == FIELD_WEB_SIDE_SR_REFUSED_LOSS;
}

static inline bool field_web_sr_accept(struct FieldWebSideEvent *event, enum FieldWebSideChoice choice, uint32_t day)
{
    if (!day || day >= UINT16_MAX) return false;
    if (field_web_sr_needs_terms(event->status)) {
        if (choice != FIELD_WEB_SIDE_AGREE || day >= UINT16_MAX - 1u) return false;
        event->status = FIELD_WEB_SIDE_SR_NEW_TERMS;
        event->day = (uint16_t)(day + 2);
        return true;
    }
    if (event->status == FIELD_WEB_SIDE_TRADE_OFFER && choice == FIELD_WEB_SIDE_TRADE) {
        event->status = FIELD_WEB_SIDE_SR_EARLY;
        event->day = (uint16_t)day;
        return true;
    }
    if ((event->status != FIELD_WEB_SIDE_REBUILD_OFFER && event->status != FIELD_WEB_SIDE_TRADE_OFFER) ||
        choice != FIELD_WEB_SIDE_AGREE) return false;
    event->status = FIELD_WEB_SIDE_SR_WINDOW;
    event->day = (uint16_t)(day + 1);
    return true;
}

static inline bool field_web_sr_repay(struct FieldWebSideEvent *event, uint32_t day)
{
    if (event->id != FIELD_WEB_SIDE_SWEET_REVENGE || !field_web_sr_needs_terms(event->status) ||
        !day || day >= UINT16_MAX) return false;
    event->status = FIELD_WEB_SIDE_SR_REPAID;
    event->day = (uint16_t)(day + 1);
    return true;
}

static inline bool field_web_sa_may_withdraw(uint8_t status)
{
    return status == FIELD_WEB_SIDE_REBUILD_OFFER || status == FIELD_WEB_SIDE_TRADE_OFFER ||
        status == FIELD_WEB_SIDE_SA_BOOKED || status == FIELD_WEB_SIDE_SA_CHECK ||
        status == FIELD_WEB_SIDE_SA_CONFIRMED;
}

static inline bool field_web_sa_accept(struct FieldWebSideEvent *event,
                                       enum FieldWebSideChoice choice, uint32_t day)
{
    if (!day || day >= UINT16_MAX) return false;
    if (event->status == FIELD_WEB_SIDE_TRADE_OFFER) {
        if (choice == FIELD_WEB_SIDE_TRADE && event->sector != event->alternate_sector)
            event->sector = event->alternate_sector;
        else if (choice != FIELD_WEB_SIDE_AGREE) return false;
        event->status = FIELD_WEB_SIDE_SA_CHECK;
        event->alternate_sector = 0;
        return true;
    }
    if (choice != FIELD_WEB_SIDE_AGREE) return false;
    if (event->status == FIELD_WEB_SIDE_REBUILD_OFFER)
        event->status = FIELD_WEB_SIDE_SA_BOOKED;
    else if (event->status == FIELD_WEB_SIDE_SA_MISSED)
        event->status = FIELD_WEB_SIDE_SA_REBOOKED;
    else return false;
    event->day = (uint16_t)(day + 1);
    return true;
}

static inline bool field_web_sa_reopen(struct FieldWebSideEvent *event, uint32_t day)
{
    if (event->id != FIELD_WEB_SIDE_SAN_AMARO || event->status != FIELD_WEB_SIDE_SA_REFUSED ||
        !day || day >= UINT16_MAX) return false;
    event->status = FIELD_WEB_SIDE_SA_REBOOKED;
    event->day = (uint16_t)(day + 1);
    return true;
}

static inline bool field_web_hd_accept(struct FieldWebSideEvent *event, enum FieldWebSideChoice choice,
                                      uint32_t day, unsigned hour)
{
    if (!day || day >= UINT16_MAX || hour >= 24) return false;
    switch (event->status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER:
        if (choice != FIELD_WEB_SIDE_AGREE) return false;
        event->status = FIELD_WEB_SIDE_HD_FULL;
        break;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        if (choice == FIELD_WEB_SIDE_TRADE) {
            event->status = FIELD_WEB_SIDE_HD_MEDICAL;
            event->day = (uint16_t)(day + (hour >= FIELD_WEB_HD_CLOSE_HOUR));
            return true;
        }
        if (choice != FIELD_WEB_SIDE_AGREE) return false;
        event->status = FIELD_WEB_SIDE_HD_TOOLS;
        break;
    case FIELD_WEB_SIDE_WITHHELD:
        if (choice != FIELD_WEB_SIDE_AGREE) return false;
        event->status = FIELD_WEB_SIDE_HD_ROUTE;
        return true;
    default:
        return false;
    }
    event->day = (uint16_t)(day + 1);
    return true;
}

static inline bool field_web_hd_confirm_route(struct FieldWebSideEvent *event, uint8_t destination, uint32_t day)
{
    if (event->id != FIELD_WEB_SIDE_HARD_TO_DIE || event->status != FIELD_WEB_SIDE_HD_ROUTE ||
        event->sector != destination || !day || day >= UINT16_MAX) return false;
    event->status = FIELD_WEB_SIDE_HD_REBOOKED;
    event->day = (uint16_t)(day + 1);
    return true;
}

static inline bool field_web_rubicon_accept(struct FieldWebSideEvent *event, enum FieldWebSideChoice choice,
                                           uint32_t day, unsigned hour)
{
    if (!day || day >= UINT16_MAX || hour >= 24) return false;
    if (event->status == FIELD_WEB_SIDE_TRADE_OFFER && choice == FIELD_WEB_SIDE_TRADE) {
        event->status = FIELD_WEB_SIDE_RUBICON_EARLY;
        event->day = (uint16_t)(day + (hour >= FIELD_WEB_RUBICON_EARLY_CLOSE));
        return true;
    }
    if (choice != FIELD_WEB_SIDE_AGREE ||
        (event->status != FIELD_WEB_SIDE_REBUILD_OFFER && event->status != FIELD_WEB_SIDE_TRADE_OFFER))
        return false;
    event->status = FIELD_WEB_SIDE_RUBICON_FULL;
    event->day = (uint16_t)(day + 1);
    return true;
}

static inline bool field_web_rubicon_repay(struct FieldWebSideEvent *event, uint32_t day)
{
    if (event->id != FIELD_WEB_SIDE_RUBICON || event->status != FIELD_WEB_SIDE_WITHHELD ||
        !day || day >= UINT16_MAX) return false;
    event->status = FIELD_WEB_SIDE_RUBICON_REPAID;
    event->day = (uint16_t)(day + 1);
    return true;
}

static inline bool field_web_side_accept_at(struct FieldWebSideEvent *event,
                                            enum FieldWebSideChoice choice, uint32_t day, unsigned hour)
{
    if (event->id == FIELD_WEB_SIDE_OMERTA) return field_web_omerta_accept(event, choice, day);
    if (event->id == FIELD_WEB_SIDE_DRASSEN) return field_web_drassen_accept(event, choice, day);
    if (event->id == FIELD_WEB_SIDE_BIOHAZARD) return field_web_biohazard_accept(event, choice, day);
    if (event->id == FIELD_WEB_SIDE_TRACONA_EXPANDED) return field_web_expanded_accept(event, choice, day);
    if (event->id == FIELD_WEB_SIDE_SIERRA_GORDA) return field_web_sierra_accept(event, choice, day);
    if (event->id == FIELD_WEB_SIDE_URBAN_CHAOS) return field_web_urban_accept(event, choice, day);
    if (event->id == FIELD_WEB_SIDE_VENGEANCE) return field_web_vengeance_accept(event, choice, day);
    if (event->id == FIELD_WEB_SIDE_WILDFIRE) return field_web_wildfire_accept(event, choice, day);
    if (event->id == FIELD_WEB_SIDE_DEIDRANNA_LIVES) return field_web_dl_accept(event, choice, day);
    if (event->id == FIELD_WEB_SIDE_ARULCO_VACATIONS) return field_web_av_accept(event, choice, day);
    if (event->id == FIELD_WEB_SIDE_AIMNAS) return field_web_aimnas_accept(event, choice, day);
    if (event->id == FIELD_WEB_SIDE_AFS) return field_web_afs_accept(event, choice, day);
    if (event->id == FIELD_WEB_SIDE_RENEGADE) return field_web_rr_accept(event, choice, day);
    if (event->id == FIELD_WEB_SIDE_BLOODY_GROUNDS) return field_web_bg_accept(event, choice, day);
    if (event->id == FIELD_WEB_SIDE_FIGHT_FOR_FREEDOM) return field_web_fff_accept(event, choice, day);
    if (event->id == FIELD_WEB_SIDE_SWEET_REVENGE) return field_web_sr_accept(event, choice, day);
    if (event->id == FIELD_WEB_SIDE_SAN_AMARO) return field_web_sa_accept(event, choice, day);
    if (event->id == FIELD_WEB_SIDE_HARD_TO_DIE) return field_web_hd_accept(event, choice, day, hour);
    if (event->id == FIELD_WEB_SIDE_RUBICON) return field_web_rubicon_accept(event, choice, day, hour);
    if (event->id == FIELD_WEB_SIDE_CRITICAL_EDGE) {
        if (!day || hour >= 24) return false;
        uint8_t status;
        unsigned delay;
        if (event->status == FIELD_WEB_SIDE_TRADE_OFFER && choice == FIELD_WEB_SIDE_TRADE) {
            status = FIELD_WEB_SIDE_CE_EARLY;
            delay = hour >= FIELD_WEB_CE_CLOSE_HOUR;
        } else if (choice == FIELD_WEB_SIDE_AGREE &&
                   (event->status == FIELD_WEB_SIDE_REBUILD_OFFER || event->status == FIELD_WEB_SIDE_TRADE_OFFER)) {
            status = FIELD_WEB_SIDE_CE_FULL;
            delay = 1;
        } else if (choice == FIELD_WEB_SIDE_AGREE &&
                   (event->status == FIELD_WEB_SIDE_WITHHELD || event->status == FIELD_WEB_SIDE_CE_MISSED)) {
            status = FIELD_WEB_SIDE_CE_REBOOKED;
            delay = 2;
        } else {
            return false;
        }
        if (day > UINT16_MAX - delay) return false;
        event->status = status;
        event->day = (uint16_t)(day + delay);
        return true;
    }
    if (event->id == FIELD_WEB_SIDE_SOG69) {
        if (choice != FIELD_WEB_SIDE_AGREE || !day || day >= UINT16_MAX) return false;
        if (event->status == FIELD_WEB_SIDE_REBUILD_OFFER) {
            event->status = FIELD_WEB_SIDE_SOG_RESERVED;
            event->day = (uint16_t)(day + 1);
        } else if (event->status == FIELD_WEB_SIDE_TRADE_OFFER) {
            event->status = FIELD_WEB_SIDE_SOG_CONFIRM;
            event->day = 0;
        } else return false;
        return true;
    }
    if (event->id == FIELD_WEB_SIDE_SHADY_JOB) {
        if (!day || day >= UINT16_MAX || (choice != FIELD_WEB_SIDE_AGREE && choice != FIELD_WEB_SIDE_TRADE)) return false;
        if (event->status == FIELD_WEB_SIDE_REBUILD_OFFER && choice == FIELD_WEB_SIDE_AGREE) {
            event->status = FIELD_WEB_SIDE_SHADY_STANDARD;
            event->day = (uint16_t)(day + 1);
        } else if (event->status == FIELD_WEB_SIDE_TRADE_OFFER) {
            event->status = choice == FIELD_WEB_SIDE_AGREE ? FIELD_WEB_SIDE_SHADY_WINDOW : FIELD_WEB_SIDE_SHADY_SMALL;
            event->day = (uint16_t)(day + (choice == FIELD_WEB_SIDE_AGREE));
        } else return false;
        return true;
    }
    if (event->id == FIELD_WEB_SIDE_BACK_TO_BUSINESS) {
        if (!day || day >= UINT16_MAX || (choice != FIELD_WEB_SIDE_AGREE && choice != FIELD_WEB_SIDE_TRADE)) return false;
        switch (event->status) {
        case FIELD_WEB_SIDE_REBUILD_OFFER:
            if (choice != FIELD_WEB_SIDE_AGREE || event->sector == event->alternate_sector) return false;
            event->status = FIELD_WEB_SIDE_B2B_DISPATCH;
            return true;
        case FIELD_WEB_SIDE_WITHHELD:
            if (choice != FIELD_WEB_SIDE_AGREE) return false;
            event->status = FIELD_WEB_SIDE_B2B_PROOF;
            event->day = (uint16_t)(day + 1);
            return true;
        case FIELD_WEB_SIDE_B2B_PROOF:
            if (!event->day || day < event->day) return false;
            break;
        case FIELD_WEB_SIDE_TRADE_OFFER:
            break;
        default: return false;
        }
        event->status = choice == FIELD_WEB_SIDE_TRADE ? FIELD_WEB_SIDE_B2B_CASH : FIELD_WEB_SIDE_B2B_TOOLS;
        event->day = (uint16_t)day;
        return true;
    }
    if (event->id == FIELD_WEB_SIDE_TRACONA) {
        if (choice != FIELD_WEB_SIDE_AGREE || !day || day >= UINT16_MAX) return false;
        switch (event->status) {
        case FIELD_WEB_SIDE_REBUILD_OFFER:
            event->status = FIELD_WEB_SIDE_TRACONA_MORNING;
            event->day = (uint16_t)(day + 1);
            return true;
        case FIELD_WEB_SIDE_TRADE_OFFER:
            event->status = FIELD_WEB_SIDE_TRACONA_SIGNAL;
            event->day = (uint16_t)day;
            return true;
        case FIELD_WEB_SIDE_WITHHELD:
            event->status = FIELD_WEB_SIDE_TRACONA_FILED;
            event->day = 0;
            return true;
        default: return false;
        }
    }
    if (event->id != FIELD_WEB_SIDE_NIGHT_OPS) return field_web_side_choose(event, choice, day);
    if (!day || day >= UINT16_MAX - 1 || hour >= 24) return false;
    switch (event->status) {
    case FIELD_WEB_SIDE_REBUILD_OFFER:
        if (choice != FIELD_WEB_SIDE_AGREE) return false;
        event->status = FIELD_WEB_SIDE_NIGHT_RELAY;
        break;
    case FIELD_WEB_SIDE_TRADE_OFFER:
        if (choice != FIELD_WEB_SIDE_AGREE && choice != FIELD_WEB_SIDE_TRADE) return false;
        event->status = choice == FIELD_WEB_SIDE_AGREE ? FIELD_WEB_SIDE_NIGHT_RELAY : FIELD_WEB_SIDE_NIGHT_BATTERIES;
        break;
    case FIELD_WEB_SIDE_WITHHELD:
        if (choice != FIELD_WEB_SIDE_AGREE) return false;
        event->status = FIELD_WEB_SIDE_NIGHT_DAY_DESK;
        break;
    default:
        return false;
    }
    event->day = (uint16_t)(day + (hour >= FIELD_WEB_NIGHT_DUSK));
    return true;
}

static inline bool field_web_side_expire(struct FieldWebSideEvent *event, uint32_t day, unsigned hour)
{
    if (event->id == FIELD_WEB_SIDE_RUBICON &&
        (event->status == FIELD_WEB_SIDE_RUBICON_EARLY || event->status == FIELD_WEB_SIDE_RUBICON_FULL)) {
        const unsigned close = event->status == FIELD_WEB_SIDE_RUBICON_EARLY ?
            FIELD_WEB_RUBICON_EARLY_CLOSE : FIELD_WEB_RUBICON_LATE_CLOSE;
        if (!event->day || day < event->day || (day == event->day && hour < close)) return false;
        event->status = FIELD_WEB_SIDE_WITHHELD;
        event->day = 0;
        return true;
    }
    if (event->id == FIELD_WEB_SIDE_HARD_TO_DIE && event->status >= FIELD_WEB_SIDE_HD_FULL &&
        event->status <= FIELD_WEB_SIDE_HD_MEDICAL) {
        if (!event->day || day < event->day || (day == event->day && hour < FIELD_WEB_HD_CLOSE_HOUR))
            return false;
        event->status = FIELD_WEB_SIDE_WITHHELD;
        event->day = 0;
        return true;
    }
    if (event->id == FIELD_WEB_SIDE_CRITICAL_EDGE &&
        (event->status == FIELD_WEB_SIDE_CE_EARLY || event->status == FIELD_WEB_SIDE_CE_FULL)) {
        if (!event->day || day < event->day || (day == event->day && hour < FIELD_WEB_CE_CLOSE_HOUR))
            return false;
        event->status = FIELD_WEB_SIDE_CE_MISSED;
        event->day = 0;
        return true;
    }
    if (event->id == FIELD_WEB_SIDE_SAN_AMARO &&
        (event->status == FIELD_WEB_SIDE_SA_BOOKED || event->status == FIELD_WEB_SIDE_SA_CONFIRMED)) {
        if (!event->day || day < event->day || (day == event->day && hour < FIELD_WEB_SA_CLOSE_HOUR))
            return false;
        event->status = FIELD_WEB_SIDE_SA_MISSED;
        event->day = 0;
        return true;
    }
    if (event->id == FIELD_WEB_SIDE_SWEET_REVENGE && event->status == FIELD_WEB_SIDE_SR_WINDOW) {
        if (!event->day || day < event->day || (day == event->day && hour < FIELD_WEB_SR_CLOSE_HOUR))
            return false;
        event->status = FIELD_WEB_SIDE_SR_MISSED;
        event->day = 0;
        return true;
    }
    if (event->id == FIELD_WEB_SIDE_SOG69 && event->status == FIELD_WEB_SIDE_SOG_WINDOW) {
        if (!event->day || day < event->day || (day == event->day && hour < FIELD_WEB_SOG_CLOSE_HOUR))
            return false;
        event->status = FIELD_WEB_SIDE_SOG_MISSED;
        event->day = 0;
        return true;
    }
    if (event->id == FIELD_WEB_SIDE_SIERRA_GORDA && event->status == FIELD_WEB_SIDE_SIERRA_CALLBACK) {
        if (!event->day || day < event->day || (day == event->day && hour < FIELD_WEB_SIERRA_CLOSE_HOUR))
            return false;
        event->status = FIELD_WEB_SIDE_SIERRA_MISSED;
        event->day = 0;
        return true;
    }
    if (event->id == FIELD_WEB_SIDE_SHADY_JOB && event->status == FIELD_WEB_SIDE_SHADY_WINDOW) {
        if (!event->day || day < event->day || (day == event->day && hour < FIELD_WEB_SHADY_CLOSE_HOUR))
            return false;
        event->status = FIELD_WEB_SIDE_SHADY_MISSED;
        event->day = 0;
        return true;
    }
    if (event->id == FIELD_WEB_SIDE_DRASSEN && event->status == FIELD_WEB_SIDE_DRASSEN_WINDOW) {
        if (!event->day || day < event->day ||
            (day == event->day && hour < FIELD_WEB_DRASSEN_CLOSE_HOUR)) return false;
        event->status = FIELD_WEB_SIDE_DRASSEN_MISSED;
        event->day = 0;
        return true;
    }
    if (event->id == FIELD_WEB_SIDE_NIGHT_OPS && event->day &&
        (event->status == FIELD_WEB_SIDE_NIGHT_RELAY || event->status == FIELD_WEB_SIDE_NIGHT_BATTERIES)) {
        const uint32_t morning = (uint32_t)event->day + 1;
        const unsigned cutoff = event->status == FIELD_WEB_SIDE_NIGHT_RELAY ?
            FIELD_WEB_NIGHT_DAWN : FIELD_WEB_NIGHT_BATTERY_CLOSE;
        if (day < morning || (day == morning && hour < cutoff)) return false;
        event->status = FIELD_WEB_SIDE_NIGHT_MISSED;
        event->day = 0;
        return true;
    }
    const bool legion = event->id == FIELD_WEB_SIDE_LEGION && event->status == FIELD_WEB_SIDE_LEGION_WINDOW;
    const bool omerta = event->id == FIELD_WEB_SIDE_OMERTA && event->status == FIELD_WEB_SIDE_OMERTA_APOLOGY;
    const unsigned cutoff = omerta ? FIELD_WEB_OMERTA_CLOSE_HOUR : FIELD_WEB_LEGION_CLOSE_HOUR;
    if ((!legion && !omerta) || !event->day || day < event->day || (day == event->day && hour < cutoff)) return false;
    event->status = omerta ? FIELD_WEB_SIDE_OMERTA_MISSED : FIELD_WEB_SIDE_LEGION_MISSED;
    event->day = 0;
    return true;
}

static inline unsigned field_web_shady_kits(uint8_t status)
{
    switch (status) {
    case FIELD_WEB_SIDE_SHADY_STANDARD: return 2;
    case FIELD_WEB_SIDE_SHADY_WINDOW: return 3;
    case FIELD_WEB_SIDE_SHADY_SMALL: return 1;
    default: return 0;
    }
}

static inline unsigned field_web_sierra_kits(uint8_t status)
{
    switch (status) {
    case FIELD_WEB_SIDE_SIERRA_PICKUP:
    case FIELD_WEB_SIDE_SIERRA_REOPENED: return 2;
    case FIELD_WEB_SIDE_SIERRA_CALLBACK: return 1;
    case FIELD_WEB_SIDE_SIERRA_SWAP: return 3;
    default: return 0;
    }
}

static inline unsigned field_web_wildfire_kits(uint8_t status)
{
    switch (status) {
    case FIELD_WEB_SIDE_WILDFIRE_BOOKED: return 3;
    case FIELD_WEB_SIDE_WILDFIRE_SMALL: return 1;
    case FIELD_WEB_SIDE_WILDFIRE_REMAINING:
    case FIELD_WEB_SIDE_WILDFIRE_REOPENED: return 2;
    default: return 0;
    }
}

static inline bool field_web_side_available(struct FieldWebSideEvent event, uint32_t day, unsigned hour)
{
    if (event.id == FIELD_WEB_SIDE_RUBICON) {
        if (!event.day || day < event.day) return false;
        if (event.status == FIELD_WEB_SIDE_RUBICON_EARLY)
            return day == event.day && hour >= FIELD_WEB_RUBICON_EARLY_OPEN && hour < FIELD_WEB_RUBICON_EARLY_CLOSE;
        return (event.status == FIELD_WEB_SIDE_RUBICON_REPAID ||
            (day == event.day && event.status == FIELD_WEB_SIDE_RUBICON_FULL)) &&
            hour >= FIELD_WEB_RUBICON_LATE_OPEN && hour < FIELD_WEB_RUBICON_LATE_CLOSE;
    }
    if (event.id == FIELD_WEB_SIDE_HARD_TO_DIE) {
        if (!event.day || day < event.day || hour < FIELD_WEB_HD_OPEN_HOUR || hour >= FIELD_WEB_HD_CLOSE_HOUR)
            return false;
        return event.status == FIELD_WEB_SIDE_HD_REBOOKED ||
            (day == event.day && event.status >= FIELD_WEB_SIDE_HD_FULL && event.status <= FIELD_WEB_SIDE_HD_MEDICAL);
    }
    if (event.id == FIELD_WEB_SIDE_CRITICAL_EDGE) {
        if (!event.day || day < event.day || hour < FIELD_WEB_CE_OPEN_HOUR || hour >= FIELD_WEB_CE_CLOSE_HOUR)
            return false;
        return event.status == FIELD_WEB_SIDE_CE_REBOOKED ||
            (day == event.day && (event.status == FIELD_WEB_SIDE_CE_EARLY || event.status == FIELD_WEB_SIDE_CE_FULL));
    }
    if (event.id == FIELD_WEB_SIDE_SAN_AMARO) {
        if (event.status == FIELD_WEB_SIDE_SA_CHECK) return day && day < UINT16_MAX;
        if (!event.day || day < event.day || hour < FIELD_WEB_SA_OPEN_HOUR || hour >= FIELD_WEB_SA_CLOSE_HOUR)
            return false;
        if (event.status == FIELD_WEB_SIDE_SA_REBOOKED) return true;
        return day == event.day &&
            (event.status == FIELD_WEB_SIDE_SA_BOOKED || event.status == FIELD_WEB_SIDE_SA_CONFIRMED);
    }
    if (event.id == FIELD_WEB_SIDE_SWEET_REVENGE) {
        if (!event.day || day < event.day) return false;
        if (event.status == FIELD_WEB_SIDE_SR_WINDOW)
            return day == event.day && hour >= FIELD_WEB_SR_OPEN_HOUR && hour < FIELD_WEB_SR_CLOSE_HOUR;
        return event.status == FIELD_WEB_SIDE_SR_EARLY || event.status == FIELD_WEB_SIDE_SR_NEW_TERMS ||
            event.status == FIELD_WEB_SIDE_SR_REPAID;
    }
    if (event.id == FIELD_WEB_SIDE_FIGHT_FOR_FREEDOM) {
        if (event.status == FIELD_WEB_SIDE_FFF_DISPATCH)
            return event.sector != event.alternate_sector && day && day < UINT16_MAX;
        return event.day && day >= event.day &&
            (event.status == FIELD_WEB_SIDE_FFF_TRANSPORT || event.status == FIELD_WEB_SIDE_FFF_TOOLS ||
             event.status == FIELD_WEB_SIDE_FFF_MEDICAL || event.status == FIELD_WEB_SIDE_FFF_REOPENED);
    }
    if (event.id == FIELD_WEB_SIDE_RENEGADE) {
        if (event.status == FIELD_WEB_SIDE_RR_INTRODUCTION) return day && day < UINT16_MAX;
        if (!event.day || day < event.day) return false;
        return event.status == FIELD_WEB_SIDE_RR_REGISTERED || event.status == FIELD_WEB_SIDE_RR_TOOL_TRADE ||
            event.status == FIELD_WEB_SIDE_RR_AID_TRADE;
    }
    if (event.id == FIELD_WEB_SIDE_AFS) {
        if (event.status == FIELD_WEB_SIDE_AFS_INVENTORY) return day && day < UINT16_MAX;
        if (!event.day || day < event.day) return false;
        return event.status == FIELD_WEB_SIDE_AFS_BOOKED || event.status == FIELD_WEB_SIDE_AFS_PATCH ||
            event.status == FIELD_WEB_SIDE_AFS_REPLACE || event.status == FIELD_WEB_SIDE_AFS_REOPENED;
    }
    if (event.id == FIELD_WEB_SIDE_AIMNAS) {
        switch (event.status) {
        case FIELD_WEB_SIDE_AIMNAS_DISPATCH:
            return day && day <= (uint32_t)UINT16_MAX - (event.sector == event.alternate_sector ? 1u : 2u);
        case FIELD_WEB_SIDE_AIMNAS_RETURN:
            return day && day < UINT16_MAX;
        case FIELD_WEB_SIDE_AIMNAS_LONG:
        case FIELD_WEB_SIDE_AIMNAS_LOCAL:
        case FIELD_WEB_SIDE_AIMNAS_NEAR:
        case FIELD_WEB_SIDE_AIMNAS_FAR:
        case FIELD_WEB_SIDE_AIMNAS_REOPENED:
            return event.day && day >= event.day;
        default: return false;
        }
    }
    if (event.id == FIELD_WEB_SIDE_ARULCO_VACATIONS) {
        if (!event.day || day < event.day) return false;
        if (event.status == FIELD_WEB_SIDE_AV_BOOKED)
            return hour >= FIELD_WEB_AV_OPEN_HOUR && hour < FIELD_WEB_AV_CLOSE_HOUR;
        return event.status == FIELD_WEB_SIDE_AV_TOOLS || event.status == FIELD_WEB_SIDE_AV_PROVISIONS;
    }
    if (event.id == FIELD_WEB_SIDE_DEIDRANNA_LIVES) {
        if (event.status == FIELD_WEB_SIDE_DL_VERIFY) return day && day < UINT16_MAX;
        if (!event.day || day < event.day) return false;
        if (event.status == FIELD_WEB_SIDE_DL_BOOKED)
            return hour >= FIELD_WEB_DL_OPEN_HOUR && hour < FIELD_WEB_DL_CLOSE_HOUR;
        return event.status == FIELD_WEB_SIDE_DL_PUBLISHED;
    }
    if (event.id == FIELD_WEB_SIDE_WILDFIRE) {
        if (!event.day || day < event.day) return false;
        switch (event.status) {
        case FIELD_WEB_SIDE_WILDFIRE_BOOKED:
            return hour >= FIELD_WEB_WILDFIRE_OPEN_HOUR && hour < FIELD_WEB_WILDFIRE_CLOSE_HOUR;
        case FIELD_WEB_SIDE_WILDFIRE_DONATE: return day < UINT16_MAX;
        case FIELD_WEB_SIDE_WILDFIRE_SMALL:
        case FIELD_WEB_SIDE_WILDFIRE_REMAINING:
        case FIELD_WEB_SIDE_WILDFIRE_REOPENED: return true;
        default: return false;
        }
    }
    if (event.id == FIELD_WEB_SIDE_VENGEANCE) {
        if (!event.day || day < event.day) return false;
        if (event.status == FIELD_WEB_SIDE_VENGEANCE_BOOKED)
            return hour >= FIELD_WEB_VENGEANCE_OPEN_HOUR && hour < FIELD_WEB_VENGEANCE_CLOSE_HOUR;
        return event.status >= FIELD_WEB_SIDE_VENGEANCE_CHECK_NEAR && event.status <= FIELD_WEB_SIDE_VENGEANCE_REOPENED;
    }
    if (event.id == FIELD_WEB_SIDE_URBAN_CHAOS) {
        if (!event.day || day < event.day) return false;
        switch (event.status) {
        case FIELD_WEB_SIDE_URBAN_SHARED:
            return hour >= FIELD_WEB_URBAN_OPEN_HOUR && hour < FIELD_WEB_URBAN_CLOSE_HOUR;
        case FIELD_WEB_SIDE_URBAN_MEDICAL:
        case FIELD_WEB_SIDE_URBAN_SERVICE: return day < UINT16_MAX;
        case FIELD_WEB_SIDE_URBAN_TOOLS:
        case FIELD_WEB_SIDE_URBAN_RETURN:
        case FIELD_WEB_SIDE_URBAN_REOPENED: return true;
        default: return false;
        }
    }
    if (event.id == FIELD_WEB_SIDE_METAVIRA)
        return field_web_side_due(event, day);
    if (event.id == FIELD_WEB_SIDE_SHADY_JOB) {
        if (!event.day || day < event.day) return false;
        if (event.status == FIELD_WEB_SIDE_SHADY_WINDOW)
            return day == event.day && hour >= FIELD_WEB_SHADY_OPEN_HOUR && hour < FIELD_WEB_SHADY_CLOSE_HOUR;
        return field_web_shady_kits(event.status) != 0;
    }
    if (event.id == FIELD_WEB_SIDE_SIERRA_GORDA) {
        if (!event.day || day < event.day) return false;
        if (event.status == FIELD_WEB_SIDE_SIERRA_CALLBACK)
            return day == event.day && hour >= FIELD_WEB_SIERRA_OPEN_HOUR && hour < FIELD_WEB_SIERRA_CLOSE_HOUR;
        if (event.status == FIELD_WEB_SIDE_SIERRA_AID) return day < UINT16_MAX;
        return field_web_sierra_kits(event.status) != 0;
    }
    if (event.id == FIELD_WEB_SIDE_SOG69) {
        if (event.status == FIELD_WEB_SIDE_SOG_CONFIRM) return day && day < UINT16_MAX;
        if (!event.day || day < event.day) return false;
        if (event.status == FIELD_WEB_SIDE_SOG_WINDOW)
            return day == event.day && hour >= FIELD_WEB_SOG_OPEN_HOUR && hour < FIELD_WEB_SOG_CLOSE_HOUR;
        return event.status == FIELD_WEB_SIDE_SOG_RESERVED;
    }
    if (event.id == FIELD_WEB_SIDE_BACK_TO_BUSINESS) {
        if (event.status == FIELD_WEB_SIDE_B2B_DISPATCH)
            return day && day < UINT16_MAX && event.sector != event.alternate_sector;
        return event.day && day >= event.day && event.status >= FIELD_WEB_SIDE_B2B_DELIVERY &&
            event.status <= FIELD_WEB_SIDE_B2B_CASH;
    }
    if (event.id == FIELD_WEB_SIDE_TRACONA_EXPANDED) {
        if (event.status == FIELD_WEB_SIDE_EXPANDED_DEPARTURE)
            return day && day < UINT16_MAX && event.sector != event.alternate_sector;
        if (!event.day || day < event.day) return false;
        switch (event.status) {
        case FIELD_WEB_SIDE_EXPANDED_MAIN:
        case FIELD_WEB_SIDE_EXPANDED_NEAR:
        case FIELD_WEB_SIDE_EXPANDED_FORWARD:
        case FIELD_WEB_SIDE_EXPANDED_RESTORED: return true;
        case FIELD_WEB_SIDE_EXPANDED_ARRIVAL: return day < UINT16_MAX;
        default: return false;
        }
    }
    if (event.id == FIELD_WEB_SIDE_TRACONA && event.day && day >= event.day) {
        switch (event.status) {
        case FIELD_WEB_SIDE_TRACONA_MORNING:
            return hour >= FIELD_WEB_TRACONA_OPEN_HOUR && hour < FIELD_WEB_TRACONA_CLOSE_HOUR;
        case FIELD_WEB_SIDE_TRACONA_SIGNAL: return day < UINT16_MAX;
        case FIELD_WEB_SIDE_TRACONA_BATTERIES: return true;
        default: return false;
        }
    }
    if (event.id == FIELD_WEB_SIDE_BIOHAZARD)
        return event.day && day >= event.day &&
            event.status >= FIELD_WEB_SIDE_BIOHAZARD_RESERVED && event.status <= FIELD_WEB_SIDE_BIOHAZARD_REOPENED &&
            (event.status != FIELD_WEB_SIDE_BIOHAZARD_AID || day < UINT16_MAX);
    if (event.id == FIELD_WEB_SIDE_DRASSEN && event.day && day >= event.day) {
        if (event.status == FIELD_WEB_SIDE_DRASSEN_WINDOW)
            return day == event.day && hour >= FIELD_WEB_DRASSEN_OPEN_HOUR && hour < FIELD_WEB_DRASSEN_CLOSE_HOUR;
        return field_web_drassen_kits(event.status) != 0;
    }
    if (event.id == FIELD_WEB_SIDE_OMERTA && event.day && day >= event.day) {
        if (event.status == FIELD_WEB_SIDE_OMERTA_APOLOGY)
            return day == event.day && hour >= FIELD_WEB_OMERTA_OPEN_HOUR && hour < FIELD_WEB_OMERTA_CLOSE_HOUR;
        return event.status == FIELD_WEB_SIDE_OMERTA_CACHE || event.status == FIELD_WEB_SIDE_OMERTA_REPORT;
    }
    if (event.id == FIELD_WEB_SIDE_NIGHT_OPS && event.day && day >= event.day) {
        const uint32_t morning = (uint32_t)event.day + 1;
        switch (event.status) {
        case FIELD_WEB_SIDE_NIGHT_RELAY:
            return (day == event.day && hour >= FIELD_WEB_NIGHT_DUSK) ||
                (day == morning && hour < FIELD_WEB_NIGHT_DAWN);
        case FIELD_WEB_SIDE_NIGHT_BATTERIES:
            return day == morning && hour >= FIELD_WEB_NIGHT_BATTERY_OPEN && hour < FIELD_WEB_NIGHT_BATTERY_CLOSE;
        case FIELD_WEB_SIDE_NIGHT_DAY_DESK:
            return hour >= FIELD_WEB_NIGHT_DAWN && hour < FIELD_WEB_NIGHT_DUSK;
        default:
            return false;
        }
    }
    if (event.id != FIELD_WEB_SIDE_LEGION || day < event.day || !event.day)
        return false;
    switch (event.status) {
    case FIELD_WEB_SIDE_LEGION_CREW:
    case FIELD_WEB_SIDE_REBUILD_WAIT:
    case FIELD_WEB_SIDE_MEDICAL_WAIT:
        return true;
    case FIELD_WEB_SIDE_LEGION_WINDOW:
        return day == event.day && hour >= FIELD_WEB_LEGION_OPEN_HOUR && hour < FIELD_WEB_LEGION_CLOSE_HOUR;
    default:
        return false;
    }
}

static inline bool field_web_side_collect(struct FieldWebSideEvent *event, uint32_t day, unsigned hour)
{
    if (event->id == FIELD_WEB_SIDE_METAVIRA)
        return field_web_metavira_complete(event, day);
    if (!field_web_side_available(*event, day, hour))
        return false;
    if (event->status == FIELD_WEB_SIDE_SA_CHECK) {
        event->status = FIELD_WEB_SIDE_SA_CONFIRMED;
        event->day = (uint16_t)(day + 1);
        return true;
    }
    if (event->status == FIELD_WEB_SIDE_FFF_DISPATCH) {
        event->status = FIELD_WEB_SIDE_FFF_TRANSPORT;
        event->sector = event->alternate_sector;
        event->alternate_sector = 0;
        event->day = (uint16_t)(day + 1);
        return true;
    }
    if (event->status == FIELD_WEB_SIDE_RR_INTRODUCTION) {
        event->status = FIELD_WEB_SIDE_RR_REGISTERED;
        event->day = (uint16_t)(day + 1);
        return true;
    }
    if (event->status == FIELD_WEB_SIDE_AFS_INVENTORY) {
        event->status = FIELD_WEB_SIDE_AFS_BOOKED;
        event->day = (uint16_t)(day + 1);
        return true;
    }
    if (event->status == FIELD_WEB_SIDE_AIMNAS_DISPATCH || event->status == FIELD_WEB_SIDE_AIMNAS_RETURN) {
        const bool local = event->sector == event->alternate_sector;
        const bool returned = event->status == FIELD_WEB_SIDE_AIMNAS_RETURN;
        event->sector = event->alternate_sector;
        event->alternate_sector = 0;
        event->status = returned ? FIELD_WEB_SIDE_AIMNAS_REOPENED :
            local ? FIELD_WEB_SIDE_AIMNAS_LOCAL : FIELD_WEB_SIDE_AIMNAS_LONG;
        event->day = (uint16_t)(day + (local || returned ? 1 : 2));
        return true;
    }
    if (event->status == FIELD_WEB_SIDE_SIERRA_AID) {
        event->status = FIELD_WEB_SIDE_SIERRA_REOPENED;
        event->day = (uint16_t)(day + 1);
        return true;
    }
    if (event->status == FIELD_WEB_SIDE_BIOHAZARD_AID) {
        event->status = FIELD_WEB_SIDE_BIOHAZARD_REOPENED;
        event->day = (uint16_t)(day + 1);
        return true;
    }
    if (event->status == FIELD_WEB_SIDE_TRACONA_SIGNAL) {
        event->status = FIELD_WEB_SIDE_TRACONA_BATTERIES;
        event->day = (uint16_t)(day + 1);
        return true;
    }
    if (event->status == FIELD_WEB_SIDE_SOG_CONFIRM) {
        event->status = FIELD_WEB_SIDE_SOG_WINDOW;
        event->day = (uint16_t)(day + 1);
        return true;
    }
    if (event->status == FIELD_WEB_SIDE_URBAN_MEDICAL || event->status == FIELD_WEB_SIDE_URBAN_SERVICE) {
        event->status = event->status == FIELD_WEB_SIDE_URBAN_MEDICAL ?
            FIELD_WEB_SIDE_URBAN_RETURN : FIELD_WEB_SIDE_URBAN_REOPENED;
        event->day = (uint16_t)(day + 1);
        return true;
    }
    if (event->status == FIELD_WEB_SIDE_WILDFIRE_DONATE) {
        event->status = FIELD_WEB_SIDE_WILDFIRE_REOPENED;
        event->day = (uint16_t)(day + 1);
        return true;
    }
    if (event->status == FIELD_WEB_SIDE_DL_VERIFY) {
        event->status = FIELD_WEB_SIDE_DL_PUBLISHED;
        event->day = (uint16_t)(day + 1);
        return true;
    }
    if (event->status == FIELD_WEB_SIDE_DL_PUBLISHED) {
        event->status = FIELD_WEB_SIDE_DL_COLLECTED;
        event->day = 0;
        return true;
    }
    if (event->status == FIELD_WEB_SIDE_EXPANDED_DEPARTURE) {
        event->status = FIELD_WEB_SIDE_EXPANDED_ARRIVAL;
        event->sector = event->alternate_sector;
        event->alternate_sector = 0;
        event->day = (uint16_t)(day + 1);
        return true;
    }
    if (event->status == FIELD_WEB_SIDE_B2B_DISPATCH) {
        event->status = FIELD_WEB_SIDE_B2B_DELIVERY;
        event->sector = event->alternate_sector;
        event->alternate_sector = 0;
        event->day = (uint16_t)(day + 1);
        return true;
    }
    if (event->status == FIELD_WEB_SIDE_EXPANDED_ARRIVAL) {
        event->status = FIELD_WEB_SIDE_EXPANDED_RESTORED;
        event->day = (uint16_t)(day + 1);
        return true;
    }
    event->status = FIELD_WEB_SIDE_SETTLED;
    event->day = 0;
    return true;
}

#endif
