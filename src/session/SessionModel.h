#ifndef ORANGIXDM_SESSIONMODEL_H
#define ORANGIXDM_SESSIONMODEL_H

#include <QAbstractListModel>
#include "SessionManager.h"

namespace OrangixDM {

class SessionModel : public QAbstractListModel
{
    Q_OBJECT

public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        NameRole,
        TypeRole,
        ExecRole
    };

    explicit SessionModel(SessionManager *manager, QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

private:
    SessionManager *m_manager = nullptr;
};

} // namespace OrangixDM

#endif // ORANGIXDM_SESSIONMODEL_H
