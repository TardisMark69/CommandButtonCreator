#ifndef CTRLTOOLTIPS_H
#define CTRLTOOLTIPS_H

// ---------------------------------------------------------------------------
// CtrlTooltips — tooltips only while Ctrl is held, everywhere in the
// program. Copied unchanged from TardisChat (Dec 11 2026), Dec 13 2026.
//
// Installed once on the application in main.cpp, so it covers every window,
// dialog, menu and list without touching any of them:
//
//   - A tooltip that would pop up while Ctrl is NOT held is swallowed.
//   - Pressing Ctrl while the mouse rests on something shows that thing's
//     tooltip at once (no need to wiggle the mouse to make one appear).
//   - Moving to something else with Ctrl still held shows its tooltip after
//     the usual short pause.
//   - Letting go of Ctrl hides the tooltip.
//
// No Q_OBJECT: it only overrides eventFilter(), so it needs no moc.
// ---------------------------------------------------------------------------

#include <QObject>
#include <QEvent>
#include <QKeyEvent>
#include <QHelpEvent>
#include <QApplication>
#include <QGuiApplication>
#include <QWidget>
#include <QCursor>
#include <QToolTip>

class CtrlTooltips : public QObject
{
public:
    explicit CtrlTooltips(QObject *parent = nullptr) : QObject(parent) {}

protected:
    bool eventFilter(QObject *watched, QEvent *event) override
    {
        switch (event->type()) {
        case QEvent::ToolTip:
            if (!ctrlHeld()) {
                QToolTip::hideText();
                return true;                    // swallowed: no tooltip
            }
            break;

        case QEvent::KeyPress: {
            auto *k = static_cast<QKeyEvent *>(event);
            // One key press reaches this filter several times (the window,
            // then each widget it propagates through); act on the first.
            if (k->key() == Qt::Key_Control && !k->isAutoRepeat()
                && !m_ctrlDown) {
                m_ctrlDown = true;
                showUnderCursor();
            }
            break;
        }
        case QEvent::KeyRelease: {
            auto *k = static_cast<QKeyEvent *>(event);
            if (k->key() == Qt::Key_Control && !k->isAutoRepeat()) {
                m_ctrlDown = false;
                QToolTip::hideText();
            }
            break;
        }
        case QEvent::ApplicationDeactivate:
            m_ctrlDown = false;                 // Ctrl released in another app
            break;
        default:
            break;
        }
        return QObject::eventFilter(watched, event);
    }

private:
    bool ctrlHeld() const
    {
        return m_ctrlDown
            || (QGuiApplication::queryKeyboardModifiers() & Qt::ControlModifier);
    }

    // Ask whatever is under the mouse for its tooltip, exactly as Qt would
    // after the hover pause. Widgets, menus and list rows all answer this.
    void showUnderCursor()
    {
        const QPoint global = QCursor::pos();
        QWidget *w = QApplication::widgetAt(global);
        if (!w)
            return;
        QHelpEvent help(QEvent::ToolTip, w->mapFromGlobal(global), global);
        QCoreApplication::sendEvent(w, &help);
    }

    bool m_ctrlDown = false;
};

#endif // CTRLTOOLTIPS_H
