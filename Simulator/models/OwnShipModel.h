#ifndef OWNSHIPMODEL_H
#define OWNSHIPMODEL_H

#include <QObject>
#include <QString>

/**
 * @brief Represents Own Ship state and geodetic/kinematic properties.
 */
class OwnShipModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString name READ name WRITE setName NOTIFY ownShipChanged)
    Q_PROPERTY(double latitude READ latitude NOTIFY ownShipChanged)
    Q_PROPERTY(double longitude READ longitude NOTIFY ownShipChanged)
    Q_PROPERTY(QString formattedLatitude READ formattedLatitude NOTIFY ownShipChanged)
    Q_PROPERTY(QString formattedLongitude READ formattedLongitude NOTIFY ownShipChanged)
    Q_PROPERTY(double course READ course WRITE setCourse NOTIFY ownShipChanged)
    Q_PROPERTY(double speed READ speed WRITE setSpeed NOTIFY ownShipChanged)
    Q_PROPERTY(double heading READ heading WRITE setHeading NOTIFY ownShipChanged)
    Q_PROPERTY(QString depth READ depth WRITE setDepth NOTIFY ownShipChanged)

public:
    explicit OwnShipModel(QObject *parent = nullptr);

    QString name() const;
    void setName(const QString &name);

    double latitude() const;
    double longitude() const;
    void setPosition(double latDeg, double lonDeg);

    QString formattedLatitude() const;
    QString formattedLongitude() const;

    double course() const;
    void setCourse(double courseDeg);

    double speed() const;
    void setSpeed(double speedKnots);

    double heading() const;
    void setHeading(double headingDeg);

    QString depth() const;
    void setDepth(const QString &depthStr);

    void advancePosition(double simDtSeconds);

    /**
     * @brief Validates and applies user-edited own-ship parameters.
     * @return Empty string on success, or validation error description.
     */
    QString validateAndApply(const QString &name,
                             const QString &latStr,
                             const QString &lonStr,
                             double courseDeg,
                             double speedKnots,
                             double headingDeg,
                             const QString &depthStr);

signals:
    void ownShipChanged();

private:
    QString m_name;
    double m_latitude;
    double m_longitude;
    double m_course;
    double m_speed;
    double m_heading;
    QString m_depth;
};

#endif // OWNSHIPMODEL_H
