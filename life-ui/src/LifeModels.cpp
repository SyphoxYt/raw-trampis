#include "LifeModels.hpp"

namespace lifeui {
    LevelsModel::LevelsModel(QObject* parent) : QAbstractListModel(parent) {}

    int LevelsModel::rowCount(const QModelIndex& parent) const {
        return parent.isValid() ? 0 : static_cast<int>(m_entries.size());
    }

    QVariant LevelsModel::data(const QModelIndex& index, int role) const {
        if (!index.isValid() || index.row() < 0 || index.row() >= m_entries.size()) return {};
        auto const& e = m_entries[index.row()];
        switch (role) {
            case KeyRole: return e.key;
            case LevelIdRole: return e.levelId;
            case NameRole: return e.name;
            case CreatorRole: return e.creator;
            case DifficultyRole: return e.effectiveDifficulty();
            case ManualDifficultyRole: return e.manualDifficulty;
            case DifficultyRankRole: return e.difficultyRank;
            case IsDemonRole: return e.isDemon;
            case IsPlatformerRole: return e.isPlatformer;
            case FirstPlayedRole: return e.firstPlayed;
            case LastPlayedRole: return e.lastPlayed;
            case PlaytimeHoursRole: return e.totalPlaytimeSec / 3600.0;
            case PlaytimeMinutesRole: return e.totalPlaytimeSec / 60.0;
            case PlaytimeSecRole: return e.totalPlaytimeSec;
            case NormalPlaytimeSecRole: return e.normalPlaytimeSec;
            case PracticePlaytimeSecRole: return e.practicePlaytimeSec;
            case AttemptsRole: return e.attempts;
            case NormalAttemptsRole: return e.normalAttempts;
            case PracticeAttemptsRole: return e.practiceAttempts;
            case DeathsRole: return e.deaths;
            case SessionsRole: return e.sessions;
            case BestNormalPctRole: return e.bestNormalPct;
            case BestPracticePctRole: return e.bestPracticePct;
            case CompletedRole: return e.completed;
            default: return {};
        }
    }

    QHash<int, QByteArray> LevelsModel::roleNames() const {
        return {
            {KeyRole, "levelKey"},
            {LevelIdRole, "levelId"},
            {NameRole, "name"},
            {CreatorRole, "creator"},
            {DifficultyRole, "difficulty"},
            {ManualDifficultyRole, "manualDifficulty"},
            {DifficultyRankRole, "difficultyRank"},
            {IsDemonRole, "isDemon"},
            {IsPlatformerRole, "isPlatformer"},
            {FirstPlayedRole, "firstPlayed"},
            {LastPlayedRole, "lastPlayed"},
            {PlaytimeHoursRole, "playtimeHours"},
            {PlaytimeMinutesRole, "playtimeMinutes"},
            {PlaytimeSecRole, "playtimeSec"},
            {NormalPlaytimeSecRole, "normalPlaytimeSec"},
            {PracticePlaytimeSecRole, "practicePlaytimeSec"},
            {AttemptsRole, "attempts"},
            {NormalAttemptsRole, "normalAttempts"},
            {PracticeAttemptsRole, "practiceAttempts"},
            {DeathsRole, "deaths"},
            {SessionsRole, "sessions"},
            {BestNormalPctRole, "bestNormalPct"},
            {BestPracticePctRole, "bestPracticePct"},
            {CompletedRole, "completed"}
        };
    }

    void LevelsModel::setEntries(QVector<LevelEntry> entries) {
        beginResetModel();
        m_entries = std::move(entries);
        endResetModel();
    }

    LevelsFilterModel::LevelsFilterModel(QObject* parent) : QSortFilterProxyModel(parent) {
        setDynamicSortFilter(true);
        sort(0, Qt::DescendingOrder);
    }

    void LevelsFilterModel::setSearchText(QString const& text) {
        if (m_searchText == text) return;
        m_searchText = text;
        invalidateFilter();
        emit searchTextChanged();
    }

    void LevelsFilterModel::setSortMode(int mode) {
        if (m_sortMode == mode) return;
        m_sortMode = mode;
        invalidate();
        sort(0, Qt::DescendingOrder);
        emit sortModeChanged();
    }

    void LevelsFilterModel::setLimitCount(int limit) {
        if (m_limitCount == limit) return;
        m_limitCount = limit;
        invalidateFilter();
        emit limitCountChanged();
    }

    void LevelsFilterModel::setOnlyCompleted(bool val) {
        if (m_onlyCompleted == val) return;
        m_onlyCompleted = val;
        invalidateFilter();
        emit onlyCompletedChanged();
    }

    void LevelsFilterModel::setOnlyDemons(bool val) {
        if (m_onlyDemons == val) return;
        m_onlyDemons = val;
        invalidateFilter();
        emit onlyDemonsChanged();
    }

    bool LevelsFilterModel::filterAcceptsRow(int sourceRow, const QModelIndex& sourceParent) const {
        auto idx = sourceModel()->index(sourceRow, 0, sourceParent);
        if (m_onlyCompleted && !idx.data(LevelsModel::CompletedRole).toBool()) return false;
        if (m_onlyDemons && !idx.data(LevelsModel::IsDemonRole).toBool()) return false;
        if (!m_searchText.trimmed().isEmpty()) {
            auto q = m_searchText.trimmed();
            auto name = idx.data(LevelsModel::NameRole).toString();
            auto creator = idx.data(LevelsModel::CreatorRole).toString();
            auto diff = idx.data(LevelsModel::DifficultyRole).toString();
            if (!name.contains(q, Qt::CaseInsensitive) &&
                !creator.contains(q, Qt::CaseInsensitive) &&
                !diff.contains(q, Qt::CaseInsensitive)) {
                return false;
            }
        }
        return true;
    }

    bool LevelsFilterModel::lessThan(const QModelIndex& left, const QModelIndex& right) const {
        auto role = LevelsModel::PlaytimeSecRole;
        switch (m_sortMode) {
            case 1: role = LevelsModel::AttemptsRole; break;
            case 2: role = LevelsModel::DeathsRole; break;
            case 3: role = LevelsModel::SessionsRole; break;
            case 4: role = LevelsModel::BestNormalPctRole; break;
            case 5: role = LevelsModel::LastPlayedRole; break;
            default: role = LevelsModel::PlaytimeSecRole; break;
        }
        return left.data(role).toDouble() < right.data(role).toDouble();
    }

    BadgesModel::BadgesModel(QObject* parent) : QAbstractListModel(parent) {}

    int BadgesModel::rowCount(const QModelIndex& parent) const {
        return parent.isValid() ? 0 : static_cast<int>(m_items.size());
    }

    QVariant BadgesModel::data(const QModelIndex& index, int role) const {
        if (!index.isValid() || index.row() < 0 || index.row() >= m_items.size()) return {};
        auto const& b = m_items[index.row()];
        switch (role) {
            case IdRole: return b.id;
            case NameRole: return b.name;
            case CategoryRole: return b.category;
            case RarityRole: return b.rarity;
            case DescriptionRole: return b.description;
            case ConditionTextRole: return b.conditionText;
            case ArtTypeRole: return b.artType;
            case UnlockedRole: return b.unlocked;
            case UnlockedAtRole: return b.unlockedAt;
            case ProgressRole: return b.progress;
            case ProgressTextRole: return b.progressText;
            case ShowcasedRole: return b.showcased;
            default: return {};
        }
    }

    QHash<int, QByteArray> BadgesModel::roleNames() const {
        return {
            {IdRole, "badgeId"},
            {NameRole, "name"},
            {CategoryRole, "category"},
            {RarityRole, "rarity"},
            {DescriptionRole, "description"},
            {ConditionTextRole, "conditionText"},
            {ArtTypeRole, "artType"},
            {UnlockedRole, "unlocked"},
            {UnlockedAtRole, "unlockedAt"},
            {ProgressRole, "progress"},
            {ProgressTextRole, "progressText"},
            {ShowcasedRole, "showcased"}
        };
    }

    void BadgesModel::setItems(QVector<BadgeItem> items) {
        beginResetModel();
        m_items = std::move(items);
        endResetModel();
    }

    HistoryModel::HistoryModel(QObject* parent) : QAbstractListModel(parent) {}

    int HistoryModel::rowCount(const QModelIndex& parent) const {
        return parent.isValid() ? 0 : static_cast<int>(m_items.size());
    }

    QVariant HistoryModel::data(const QModelIndex& index, int role) const {
        if (!index.isValid() || index.row() < 0 || index.row() >= m_items.size()) return {};
        auto const& s = m_items[index.row()];
        switch (role) {
            case IdRole: return s.id;
            case LevelKeyRole: return s.levelKey;
            case LevelNameRole: return s.levelName;
            case StartTimeRole: return s.startTime;
            case EndTimeRole: return s.endTime;
            case DurationSecRole: return s.durationSec;
            case AttemptsRole: return s.attempts;
            case DeathsRole: return s.deaths;
            case BestPctRole: return s.bestPct;
            case CompletedRole: return s.completed;
            default: return {};
        }
    }

    QHash<int, QByteArray> HistoryModel::roleNames() const {
        return {
            {IdRole, "sessionId"},
            {LevelKeyRole, "levelKey"},
            {LevelNameRole, "levelName"},
            {StartTimeRole, "startTime"},
            {EndTimeRole, "endTime"},
            {DurationSecRole, "durationSec"},
            {AttemptsRole, "attempts"},
            {DeathsRole, "deaths"},
            {BestPctRole, "bestPct"},
            {CompletedRole, "completed"}
        };
    }

    void HistoryModel::setItems(QVector<SessionItem> items) {
        beginResetModel();
        m_items = std::move(items);
        endResetModel();
    }
}
