#pragma once

#include <QAbstractListModel>
#include <QSortFilterProxyModel>
#include <QString>
#include <QVector>

namespace lifeui {
    struct LevelEntry {
        QString key;
        qint64 levelId = 0;
        QString name;
        QString creator;
        QString difficulty;
        QString manualDifficulty;
        int difficultyRank = 0;
        bool isDemon = false;
        bool isPlatformer = false;
        qint64 firstPlayed = 0;
        qint64 lastPlayed = 0;
        double totalPlaytimeSec = 0.0;
        double normalPlaytimeSec = 0.0;
        double practicePlaytimeSec = 0.0;
        qint64 attempts = 0;
        qint64 normalAttempts = 0;
        qint64 practiceAttempts = 0;
        qint64 deaths = 0;
        qint64 sessions = 0;
        qint64 successfulRuns = 0;
        qint64 failedRuns = 0;
        double bestNormalPct = 0.0;
        double bestPracticePct = 0.0;
        bool completed = false;

        [[nodiscard]] QString effectiveDifficulty() const {
            return manualDifficulty.isEmpty() ? difficulty : manualDifficulty;
        }
    };

    class LevelsModel : public QAbstractListModel {
        Q_OBJECT
    public:
        enum Roles {
            KeyRole = Qt::UserRole + 1,
            LevelIdRole,
            NameRole,
            CreatorRole,
            DifficultyRole,
            ManualDifficultyRole,
            DifficultyRankRole,
            IsDemonRole,
            IsPlatformerRole,
            FirstPlayedRole,
            LastPlayedRole,
            PlaytimeHoursRole,
            PlaytimeMinutesRole,
            PlaytimeSecRole,
            NormalPlaytimeSecRole,
            PracticePlaytimeSecRole,
            AttemptsRole,
            NormalAttemptsRole,
            PracticeAttemptsRole,
            DeathsRole,
            SessionsRole,
            BestNormalPctRole,
            BestPracticePctRole,
            CompletedRole
        };

        explicit LevelsModel(QObject* parent = nullptr);
        int rowCount(const QModelIndex& parent = QModelIndex()) const override;
        QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
        QHash<int, QByteArray> roleNames() const override;

        void setEntries(QVector<LevelEntry> entries);
        QVector<LevelEntry> const& entries() const { return m_entries; }

    private:
        QVector<LevelEntry> m_entries;
    };

    class LevelsFilterModel : public QSortFilterProxyModel {
        Q_OBJECT
        Q_PROPERTY(QString searchText READ searchText WRITE setSearchText NOTIFY searchTextChanged)
        Q_PROPERTY(int sortMode READ sortMode WRITE setSortMode NOTIFY sortModeChanged)
        Q_PROPERTY(int limitCount READ limitCount WRITE setLimitCount NOTIFY limitCountChanged)
        Q_PROPERTY(bool onlyCompleted READ onlyCompleted WRITE setOnlyCompleted NOTIFY onlyCompletedChanged)
        Q_PROPERTY(bool onlyDemons READ onlyDemons WRITE setOnlyDemons NOTIFY onlyDemonsChanged)

    public:
        explicit LevelsFilterModel(QObject* parent = nullptr);

        QString searchText() const { return m_searchText; }
        void setSearchText(QString const& text);

        int sortMode() const { return m_sortMode; }
        void setSortMode(int mode);

        int limitCount() const { return m_limitCount; }
        void setLimitCount(int limit);

        bool onlyCompleted() const { return m_onlyCompleted; }
        void setOnlyCompleted(bool val);

        bool onlyDemons() const { return m_onlyDemons; }
        void setOnlyDemons(bool val);

    signals:
        void searchTextChanged();
        void sortModeChanged();
        void limitCountChanged();
        void onlyCompletedChanged();
        void onlyDemonsChanged();

    protected:
        bool filterAcceptsRow(int sourceRow, const QModelIndex& sourceParent) const override;
        bool lessThan(const QModelIndex& left, const QModelIndex& right) const override;

    private:
        QString m_searchText;
        int m_sortMode = 0; // 0=Time, 1=Attempts, 2=Deaths, 3=Sessions, 4=BestPct, 5=Recent
        int m_limitCount = 0; // 0=All, 10, 25
        bool m_onlyCompleted = false;
        bool m_onlyDemons = false;
    };

    struct BadgeItem {
        QString id;
        QString name;
        QString category; // Time, Deaths, Progression, Dedication, Levels
        QString rarity;   // Common, Uncommon, Rare, Epic, Legendary, Mythic
        QString description;
        QString conditionText;
        QString artType;
        bool unlocked = false;
        qint64 unlockedAt = 0;
        double progress = 0.0; // 0..1
        QString progressText;
        bool showcased = false;
    };

    class BadgesModel : public QAbstractListModel {
        Q_OBJECT
    public:
        enum Roles {
            IdRole = Qt::UserRole + 1,
            NameRole,
            CategoryRole,
            RarityRole,
            DescriptionRole,
            ConditionTextRole,
            ArtTypeRole,
            UnlockedRole,
            UnlockedAtRole,
            ProgressRole,
            ProgressTextRole,
            ShowcasedRole
        };

        explicit BadgesModel(QObject* parent = nullptr);
        int rowCount(const QModelIndex& parent = QModelIndex()) const override;
        QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
        QHash<int, QByteArray> roleNames() const override;

        void setItems(QVector<BadgeItem> items);

    private:
        QVector<BadgeItem> m_items;
    };

    struct SessionItem {
        QString id;
        QString levelKey;
        QString levelName;
        qint64 startTime = 0;
        qint64 endTime = 0;
        double durationSec = 0.0;
        qint64 attempts = 0;
        qint64 deaths = 0;
        double bestPct = 0.0;
        bool completed = false;
    };

    class HistoryModel : public QAbstractListModel {
        Q_OBJECT
    public:
        enum Roles {
            IdRole = Qt::UserRole + 1,
            LevelKeyRole,
            LevelNameRole,
            StartTimeRole,
            EndTimeRole,
            DurationSecRole,
            AttemptsRole,
            DeathsRole,
            BestPctRole,
            CompletedRole
        };

        explicit HistoryModel(QObject* parent = nullptr);
        int rowCount(const QModelIndex& parent = QModelIndex()) const override;
        QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
        QHash<int, QByteArray> roleNames() const override;

        void setItems(QVector<SessionItem> items);

    private:
        QVector<SessionItem> m_items;
    };
}
