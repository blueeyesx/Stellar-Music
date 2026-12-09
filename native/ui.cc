#include "ui.h"

#include <absl/base/nullability.h>
#include <gdi.h>
#include <w32std.h>

namespace stellar_music_ui {
namespace {
void Fill(CWindowGc* absl_nonnull gc, const TRect& rect, TUint color) {
  gc->SetPenStyle(CGraphicsContext::ENullPen);
  gc->SetBrushStyle(CGraphicsContext::ESolidBrush);
  gc->SetBrushColor(TRgb((color >> 16) & 255, (color >> 8) & 255, color & 255));
  gc->DrawRect(rect);
}

TInt Draw(CWsScreenDevice* absl_nonnull screen, CWindowGc* absl_nonnull gc,
          const TSize& size, const TDesC& title, const TDesC& action,
          const TDesC& evidence, const TDesC& result_caption, bool attempted,
          TInt feature_result, const TRect& run_button, const TRect& close_button) {
  CFont* absl_nullable font = nullptr;
  const TFontSpec spec(_L("Series 60 Sans"), 20);
  if (const TInt error = screen->GetNearestFontInPixels(font, spec); error != KErrNone) return error;
  gc->UseFont(font);
  Fill(gc, TRect(TPoint(0, 0), size), 0x000b1020);
  Fill(gc, TRect(12, 16, size.iWidth - 12, 72), 0x001d3150);
  Fill(gc, TRect(12, 86, size.iWidth - 12, 218), 0x00151f35);
  Fill(gc, TRect(12, 234, size.iWidth - 12, 294),
       !attempted ? 0x002b3b55 : feature_result == KErrNone ? 0x001b705d : 0x009b4055);
  Fill(gc, run_button, 0x002c8fc4);
  Fill(gc, close_button, 0x00724c9c);
  gc->SetPenStyle(CGraphicsContext::ESolidPen);
  gc->SetPenColor(TRgb(255, 255, 255));
  gc->DrawText(title, TPoint(24, 51));
  gc->DrawText(action, TPoint(24, 132));
  gc->DrawText(evidence, TPoint(24, 178));
  if (!attempted) gc->DrawText(_L("READY - PRESS PLAY PCM TEST"), TPoint(24, 272));
  else if (feature_result == KErrNone) gc->DrawText(result_caption, TPoint(24, 272));
  else {
    TBuf<32> status;
    status.Format(_L("ERROR: %d"), feature_result);
    gc->DrawText(status, TPoint(24, 272));
  }
  gc->DrawText(_L("PLAY PCM TEST"), TPoint(run_button.iTl.iX + 14, run_button.iTl.iY + 39));
  gc->DrawText(_L("CLOSE"), TPoint(close_button.iTl.iX + 32, close_button.iTl.iY + 39));
  gc->DiscardFont();
  screen->ReleaseFont(font);
  return KErrNone;
}

TInt Display(RWsSession* absl_nonnull session, CWsScreenDevice* absl_nonnull screen,
             CWindowGc* absl_nonnull gc, const TDesC& title, const TDesC& action,
             const TDesC& evidence, const TDesC& result_caption,
             FeatureAction feature, void* absl_nullable context) {
  const TSize size = screen->SizeInPixels();
  if (size.iWidth < 300 || size.iHeight < 400) return KErrNotSupported;
  RWindowGroup group(*session);
  TInt error = group.Construct(1, ETrue);
  if (error != KErrNone) return error;
  RWindow window(*session);
  error = window.Construct(group, 2);
  if (error != KErrNone) { group.Close(); return error; }
  group.SetOrdinalPosition(0);
  window.SetExtent(TPoint(0, 0), size);
  window.SetVisible(ETrue);
  window.Activate();
  const TRect run_button(12, size.iHeight - 88, size.iWidth / 2 - 8, size.iHeight - 24);
  const TRect close_button(size.iWidth / 2 + 8, size.iHeight - 88, size.iWidth - 12, size.iHeight - 24);
  bool running = true;
  bool attempted = false;
  TInt feature_result = KErrNone;
  TRequestStatus event_status;
  TRequestStatus redraw_status;
  session->EventReady(&event_status);
  session->RedrawReady(&redraw_status);
  window.Invalidate();
  session->Flush();
  while (running) {
    User::WaitForRequest(event_status, redraw_status);
    if (event_status != KRequestPending) {
      error = event_status.Int();
      if (error != KErrNone) break;
      TWsEvent event;
      session->GetEvent(event);
      if (event.Handle() == 2 && event.Type() == EEventPointer &&
          event.Pointer()->iType == TPointerEvent::EButton1Down) {
        const TPoint point = event.Pointer()->iPosition;
        if (close_button.Contains(point)) running = false;
        else if (run_button.Contains(point)) {
          attempted = true;
          feature_result = feature(context);
          window.Invalidate();
        }
      }
      if (running) session->EventReady(&event_status);
    }
    if (running && redraw_status != KRequestPending) {
      error = redraw_status.Int();
      if (error != KErrNone) break;
      TWsRedrawEvent redraw;
      session->GetRedraw(redraw);
      if (redraw.Handle() == 2) {
        window.BeginRedraw(redraw.Rect());
        gc->Activate(window);
        error = Draw(screen, gc, size, title, action, evidence, result_caption,
                     attempted, feature_result, run_button, close_button);
        gc->Deactivate();
        window.EndRedraw();
        if (error != KErrNone) break;
      }
      session->RedrawReady(&redraw_status);
    }
    session->Flush();
  }
  session->EventReadyCancel();
  session->RedrawReadyCancel();
  if (event_status == KRequestPending) User::WaitForRequest(event_status);
  if (redraw_status == KRequestPending) User::WaitForRequest(redraw_status);
  window.Close();
  group.Close();
  session->Flush();
  return error == KErrNone && attempted ? feature_result : error;
}
}  // namespace

TInt Show(const TDesC& title, const TDesC& action, const TDesC& evidence,
          const TDesC& result_caption, FeatureAction feature, void* absl_nullable context) {
  RWsSession session;
  TInt error = session.Connect();
  if (error != KErrNone) return error;
  {
    CWsScreenDevice screen(session);
    error = screen.Construct();
    if (error == KErrNone) {
      CWindowGc gc(&screen);
      error = gc.Construct();
      if (error == KErrNone) error = Display(&session, &screen, &gc, title, action,
                                              evidence, result_caption, feature, context);
    }
  }
  session.Close();
  return error;
}
}  // namespace stellar_music_ui
