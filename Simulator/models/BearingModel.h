#ifndef BEARINGMODEL_H
#define BEARINGMODEL_H

#include <QAbstractListModel>
#include <QString>
#include <QVariantList>
#include <QVector>

struct BearingLineItem
{
    QString id;
    double bearingDeg;
    QString allegiance;
    QString colorHex;
    QString label;
    double originLat;
    double originLon;
    bool fromTrack;
};

/**
 * @brief QAbstractListModel managing AN/BRD-7 Lines of Bearing (LOB) and triangulation intersections.
 */
class BearingModel : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(int count READ rowCount NOTIFY bearingsChanged)
    Q_PROPERTY(QVariantList intersections READ intersections NOTIFY bearingsChanged)
    Q_PROPERTY(QString selectedBearingId READ selectedBearingId WRITE setSelectedBearingId NOTIFY selectedBearingChanged)
    Q_PROPERTY(QVariantMap selectedBearing READ selectedBearing NOTIFY selectedBearingChanged)

public:
    enum BearingRoles {
        IdRole = Qt::UserRole + 1,
        BearingRole,
        AllegianceRole,
        ColorHexRole,
        LabelRole,
        OriginLatRole,
        OriginLonRole,
        FromTrackRole
    };

    explicit BearingModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    QVariantList intersections() const;

    QString selectedBearingId() const;
    void setSelectedBearingId(const QString &lobId);
    QVariantMap selectedBearing() const;

    void addBearing(double bearingDeg,
                    const QString &allegiance,
                    const QString &colorHex,
                    const QString &label,
                    double originLat,
                    double originLon);

    bool removeBearing(int index);
    bool removeBearingById(const QString &lobId);
    void clearBearings();
    void recomputeIntersections(double ownLat, double ownLon);

    const QVector<BearingLineItem> &items() const;

signals:
    void bearingsChanged();
    void selectedBearingChanged();

private:
    QVariantMap itemToMap(const BearingLineItem &b) const;

    QVector<BearingLineItem> m_bearings;
    QVariantList m_intersections;
    QString m_selectedBearingId;
    int m_nextId;
};

#endif // BEARINGMODEL_H
