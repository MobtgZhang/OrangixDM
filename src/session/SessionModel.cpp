#include "SessionModel.h"

namespace OrangixDM {

SessionModel::SessionModel(SessionManager *manager, QObject *parent)
    : QAbstractListModel(parent)
    , m_manager(manager)
{
}

int SessionModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent)
    return m_manager ? m_manager->availableSessions().size() : 0;
}

QVariant SessionModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || !m_manager)
        return {};

    const auto sessions = m_manager->availableSessions();
    if (index.row() < 0 || index.row() >= sessions.size())
        return {};

    const SessionEntry &entry = sessions.at(index.row());
    switch (role) {
    case Qt::DisplayRole:
    case NameRole:
        return entry.name;
    case IdRole:
        return entry.id;
    case TypeRole:
        return entry.type;
    case ExecRole:
        return entry.exec;
    }
    return {};
}

QHash<int, QByteArray> SessionModel::roleNames() const
{
    return {
        {IdRole, "sessionId"},
        {NameRole, "sessionName"},
        {TypeRole, "sessionType"},
        {ExecRole, "sessionExec"}
    };
}

} // namespace OrangixDM
