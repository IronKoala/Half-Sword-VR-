// Real keyboard/mouse events, seen through low-level hooks (WH_KEYBOARD_LL / WH_MOUSE_LL) on a thread of their own.
// Why not GetLastInputInfo: measured 2026-12-11, Windows' last-input time also moves 1-3 s after each test game starts
// with no key, click or cursor move at all (cursor still, 10/10 resets on launches), which kept run-parallel at one game
// all night while Matthew was out. A hook only fires for real input events, so those resets never reach it.
// Injected events (SendInput: Parsec, remote desktop, scripts) are counted too but kept apart (Injected*), so a log can tell.
using System;
using System.Runtime.InteropServices;
using System.Threading;
namespace HsvrPc {
public static class HumanInput {
  delegate IntPtr HookProc(int code, IntPtr w, IntPtr l);
  [DllImport("user32.dll", SetLastError = true)] static extern IntPtr SetWindowsHookEx(int id, HookProc fn, IntPtr mod, uint tid);
  [DllImport("user32.dll")] static extern IntPtr CallNextHookEx(IntPtr h, int code, IntPtr w, IntPtr l);
  [DllImport("user32.dll")] static extern int GetMessage(out MSG m, IntPtr hwnd, uint a, uint b);
  [DllImport("kernel32.dll")] static extern IntPtr GetModuleHandle(string name);
  [DllImport("user32.dll")] static extern bool GetLastInputInfo(ref LASTINPUTINFO p);
  [StructLayout(LayoutKind.Sequential)] struct MSG { public IntPtr h; public uint msg; public IntPtr w, l; public uint t; public int x, y; }
  [StructLayout(LayoutKind.Sequential)] struct LASTINPUTINFO { public uint cbSize; public uint dwTime; }
  [StructLayout(LayoutKind.Sequential)] struct KB { public uint vk, scan, flags, time; public IntPtr extra; }
  [StructLayout(LayoutKind.Sequential)] struct MS { public int x, y; public uint data, flags, time; public IntPtr extra; }
  static HookProc kb, ms;            // kept alive: the hooks call into them
  static long lastReal = -1, lastInjected = -1;   // Environment.TickCount64-style ms, -1 = none yet
  public static long RealEvents, InjectedEvents;
  public static bool Running;
  static long Now() { return Environment.TickCount & 0xFFFFFFFFL; }
  public static void Start() {
    if (Running) return;
    var ready = new ManualResetEvent(false);
    var t = new Thread(() => {
      kb = (code, w, l) => { if (code >= 0) Note((Marshal.PtrToStructure<KB>(l).flags & 0x10) != 0); return CallNextHookEx(IntPtr.Zero, code, w, l); };
      ms = (code, w, l) => { if (code >= 0) Note((Marshal.PtrToStructure<MS>(l).flags & 0x1) != 0); return CallNextHookEx(IntPtr.Zero, code, w, l); };
      IntPtr mod = GetModuleHandle(null);
      Running = SetWindowsHookEx(13, kb, mod, 0) != IntPtr.Zero & SetWindowsHookEx(14, ms, mod, 0) != IntPtr.Zero;
      ready.Set();
      MSG m; while (GetMessage(out m, IntPtr.Zero, 0, 0) > 0) { }
    });
    t.IsBackground = true; t.Start(); ready.WaitOne(5000);
  }
  static void Note(bool injected) {
    if (injected) { Interlocked.Increment(ref InjectedEvents); Interlocked.Exchange(ref lastInjected, Now()); }
    else { Interlocked.Increment(ref RealEvents); Interlocked.Exchange(ref lastReal, Now()); }
  }
  static double Since(long t) { return t < 0 ? double.PositiveInfinity : ((Now() - t) & 0xFFFFFFFFL) / 1000.0; }
  public static double SinceReal() { return Since(Interlocked.Read(ref lastReal)); }
  public static double SinceInjected() { return Since(Interlocked.Read(ref lastInjected)); }
  public static double SinceAny() { return Math.Min(SinceReal(), SinceInjected()); }
  // Windows' own last-input time, only for logs and comparisons
  public static double SinceWindows() { var i = new LASTINPUTINFO(); i.cbSize = (uint)Marshal.SizeOf(i); GetLastInputInfo(ref i); return ((uint)Environment.TickCount - i.dwTime) / 1000.0; }
}
}
