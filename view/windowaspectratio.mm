#include "windowaspectratio.h"

#include <AppKit/AppKit.h>
#include <QWidget>
#include <algorithm>
#include <cmath>

void lockWindowAspectRatio(QWidget& window)
{
    auto* native_view = reinterpret_cast<NSView*>(window.winId());
    NSWindow* native_window = native_view.window;
    if (!native_window) {
        return;
    }

    const NSSize aspect_ratio = NSMakeSize(16, 9);
    const NSRect content = NSMakeRect(0, 0, window.width(), window.height());
    const NSSize frame_size = [native_window frameRectForContentRect:content].size;
    const CGFloat scale = std::ceil(std::max(frame_size.width / aspect_ratio.width,
                                             frame_size.height / aspect_ratio.height));
    NSRect fitted_frame = native_window.frame;
    fitted_frame.origin.y = NSMaxY(fitted_frame) - aspect_ratio.height * scale;
    fitted_frame.size = NSMakeSize(aspect_ratio.width * scale, aspect_ratio.height * scale);
    const NSSize fitted_content = [native_window contentRectForFrameRect:fitted_frame].size;

    // AppKit constrains the full frame, including the title bar, during a live resize.
    native_window.aspectRatio = aspect_ratio;
    window.resize(qRound(fitted_content.width), qRound(fitted_content.height));
    [native_window setFrame:fitted_frame display:NO];
}
