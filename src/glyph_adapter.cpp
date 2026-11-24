// Mirror's Edge's pad prompts drawn with Any360's glyph sets (Any360 docs/GLYPHS.md, section 4: this title's adapter).
//
// The game draws every pad prompt as a character of one font: its localized strings name a style and a character
// (TdGameUI.int, [TdButtonFont]: Xenon_A = "<Styles:TdButtonBarButtonXbox> A <Styles:/>"), the style's font is the
// MultiFont UI_Fonts_Xbox.UI_Fonts_XboxButtons, whose characters are cells of three 256x256 texture pages. The game
// picks the character from its own bindings (sub_82967248), so its prompts already follow a remap made in its
// bindings; what Any360 adds is the art: each cell redrawn, at 4x, with the glyph of what the control is bound to on
// the pad in the player's hands (any360::gfx::GlyphPages, through texture patches: guest memory is not written).
//
// The adapter finds the font through UE3's own tables, at addresses of this executable: the names (GNames, a TArray
// of FNameEntry pointers) and the objects (GObjObjects, a TArray of UObject pointers). No texture hash: the pages'
// addresses come from the font object (UFont::Textures -> UTexture2D -> its D3D texture's fetch constant).
#include "glyph_adapter.h"

#include <array>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstring>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#include <rex/logging.h>
#include <rex/runtime.h>
#include <rex/system/kernel_state.h>

#include "any360/gfx/glyph_pages.h"
#include "any360/host/rexglue.h"

#ifdef _WIN32
#include <windows.h>
#endif

namespace mirrorsedge {
namespace {

// UE3's tables in this executable (default.xex SHA-256 A4E0B77E..98D6).
constexpr uint32_t kGNames = 0x83105E38;       // TArray<FNameEntry*>: data, count, max
constexpr uint32_t kGObjObjects = 0x83105E5C;  // TArray<UObject*>
// UObject: Outer +0x28, Name (index, number) +0x2C, Class +0x34. FNameEntry: its text (UTF-16, big-endian) at +0x10.
constexpr uint32_t kObjName = 0x2C, kObjNumber = 0x30, kObjClass = 0x34, kNameText = 0x10;
// UFont: Characters (TArray of 24-byte FFontCharacter: U, V, USize, VSize, texture index byte) +0x3C, Textures +0x48.
// A MultiFont holds 256 characters a size, its sizes one after the other.
constexpr uint32_t kFontCharacters = 0x3C, kFontTextures = 0x48, kCharBytes = 24;
// UTexture2D -> its D3D texture: +0xB4 -> +4 -> +0x14 -> +8 the D3DBaseTexture, whose fetch constant is at +0x1C.
constexpr uint32_t kFetch = 0x1C;

uint8_t* g_base = nullptr;

bool Readable(uint32_t address, uint32_t size) {
  if (!address || uint64_t(address) + size > 0x100000000ull) return false;
#ifdef _WIN32
  // Guest pages the title never allocated are not committed: a read there would fault.
  static thread_local uintptr_t ok_begin = 0, ok_end = 0;
  const uintptr_t p = reinterpret_cast<uintptr_t>(g_base + address);
  if (p >= ok_begin && p + size <= ok_end) return true;
  MEMORY_BASIC_INFORMATION info;
  if (!VirtualQuery(reinterpret_cast<void*>(p), &info, sizeof(info)) || info.State != MEM_COMMIT ||
      (info.Protect & (PAGE_NOACCESS | PAGE_GUARD)) || !info.Protect) {
    return false;
  }
  ok_begin = reinterpret_cast<uintptr_t>(info.BaseAddress);
  ok_end = ok_begin + info.RegionSize;
  return p + size <= ok_end;
#else
  return true;
#endif
}

bool Read32(uint32_t address, uint32_t& out) {
  if (!Readable(address, 4)) return false;
  uint32_t v;
  std::memcpy(&v, g_base + address, 4);
  out = std::byteswap(v);
  return true;
}

uint32_t U32(uint32_t address) {
  uint32_t v = 0;
  Read32(address, v);
  return v;
}

// The index of `name` in GNames, or UINT32_MAX.
uint32_t FindName(const char* name) {
  const uint32_t data = U32(kGNames), count = U32(kGNames + 4);
  const size_t length = std::strlen(name);
  for (uint32_t i = 0; i < count && i < 1000000; ++i) {
    const uint32_t entry = U32(data + 4 * i);
    if (!entry || !Readable(entry + kNameText, uint32_t(2 * (length + 1)))) continue;
    const uint8_t* text = g_base + entry + kNameText;
    bool same = true;
    for (size_t c = 0; c <= length && same; ++c) {
      const uint16_t ch = uint16_t(text[2 * c] << 8 | text[2 * c + 1]);
      same = ch == (c < length ? uint8_t(name[c]) : 0);
    }
    if (same) return i;
  }
  return UINT32_MAX;
}

// The object named `name` (number 0) of class `class_name`, or 0.
uint32_t FindObject(uint32_t name, uint32_t class_name) {
  const uint32_t data = U32(kGObjObjects), count = U32(kGObjObjects + 4);
  for (uint32_t i = 0; i < count && i < 4000000; ++i) {
    const uint32_t object = U32(data + 4 * i);
    if (!object || U32(object + kObjName) != name || U32(object + kObjNumber) != 0) continue;
    const uint32_t cls = U32(object + kObjClass);
    if (cls && U32(cls + kObjName) == class_name) return object;
  }
  return 0;
}

struct Page {
  uint32_t base = 0, width = 0, height = 0;
};

// A font page's texture: its base address and size from the D3D texture's fetch constant.
bool PageOf(uint32_t texture2d, Page& page) {
  uint32_t a = U32(texture2d + 0xB4);
  a = a ? U32(a + 4) : 0;
  a = a ? U32(a + 0x14) : 0;
  const uint32_t d3d = a ? U32(a + 8) : 0;
  if (!d3d) return false;
  const uint32_t word1 = U32(d3d + kFetch + 4), word2 = U32(d3d + kFetch + 8);
  if ((word1 & 0x3F) != 0x14) return false;  // k_DXT4_5, as every page of this font
  page.base = word1 & 0xFFFFF000u;
  page.width = (word2 & 0x1FFF) + 1;
  page.height = ((word2 >> 13) & 0x1FFF) + 1;
  return page.base != 0;
}

using any360::sys::XboxControl;
using Form = any360::gfx::GlyphCell::Form;
// [TdButtonFont]'s Xenon_* characters: what each one shows.
struct CharControl {
  char code;
  XboxControl control;
  Form form;
};
constexpr CharControl kChars[] = {
    {'A', XboxControl::kA, Form::kAsBound},          {'B', XboxControl::kB, Form::kAsBound},
    {'X', XboxControl::kX, Form::kAsBound},          {'Y', XboxControl::kY, Form::kAsBound},
    {'0', XboxControl::kLb, Form::kAsBound},         {'1', XboxControl::kRb, Form::kAsBound},
    {'2', XboxControl::kLt, Form::kAsBound},         {'3', XboxControl::kRt, Form::kAsBound},
    {'4', XboxControl::kBack, Form::kAsBound},       {'5', XboxControl::kStart, Form::kAsBound},
    {'6', XboxControl::kRs, Form::kAsBound},         // RightStickButton
    {'L', XboxControl::kLeftX, Form::kWholeStick},   // LeftStick: the stick that moves
    {'R', XboxControl::kRightX, Form::kWholeStick},  // RightStick: the stick that looks
    // H and V (HorizontalStick, VerticalStick) keep the game's art: a grey stick with its arrows, no Xbox mark, right
    // for every pad (the sets have no glyph for a stick's both directions of one axis).
};

// The button font's pages and cells now (empty when the font is not loaded).
std::vector<any360::gfx::GlyphPage> ReadFont(uint32_t font) {
  std::vector<any360::gfx::GlyphPage> pages;
  const uint32_t chars = U32(font + kFontCharacters), char_count = U32(font + kFontCharacters + 4);
  const uint32_t textures = U32(font + kFontTextures), texture_count = U32(font + kFontTextures + 4);
  if (!chars || !textures || char_count == 0 || char_count > 4096 || texture_count == 0 || texture_count > 16) return pages;
  std::vector<Page> by_index(texture_count);
  for (uint32_t t = 0; t < texture_count; ++t) {
    if (!PageOf(U32(textures + 4 * t), by_index[t])) return {};
    pages.push_back({by_index[t].base, by_index[t].width, by_index[t].height, {}});
  }
  for (uint32_t size = 0; size * 256 < char_count; ++size) {
    for (const CharControl& c : kChars) {
      const uint32_t record = chars + kCharBytes * (size * 256 + uint8_t(c.code));
      if (!Readable(record, kCharBytes)) continue;
      const uint32_t u = U32(record), v = U32(record + 4), w = U32(record + 8), h = U32(record + 12);
      const uint32_t page = g_base[record + 16];
      if (!w || !h || page >= texture_count || u + w > by_index[page].width || v + h > by_index[page].height) continue;
      // Smaller than the smallest button (16 texels): not a button's art (the third size's "6" is a text digit, alone
      // on a page of its own).
      if (w < 12 || h < 12) continue;
      // The sizes share cells, and some characters share one cell (RightStickButton and RightStick both draw "RS",
      // one texel apart in height): each cell once, the first character listed for it.
      auto& cells = pages[page].cells;
      bool seen = false;
      for (const auto& cell : cells) seen |= u < cell.x + cell.width && cell.x < u + w && v < cell.y + cell.height && cell.y < v + h;
      if (!seen) cells.push_back({u, v, w, h, 0, c.control, c.form});
    }
  }
  std::erase_if(pages, [](const any360::gfx::GlyphPage& p) { return p.cells.empty(); });
  return pages;
}

bool SamePages(const std::vector<any360::gfx::GlyphPage>& a, const std::vector<any360::gfx::GlyphPage>& b) {
  if (a.size() != b.size()) return false;
  for (size_t i = 0; i < a.size(); ++i) {
    if (a[i].base != b[i].base || a[i].width != b[i].width || a[i].height != b[i].height || a[i].cells.size() != b[i].cells.size())
      return false;
    for (size_t j = 0; j < a[i].cells.size(); ++j) {
      const auto &x = a[i].cells[j], &y = b[i].cells[j];
      if (x.x != y.x || x.y != y.y || x.width != y.width || x.height != y.height || x.control != y.control || x.form != y.form)
        return false;
    }
  }
  return true;
}

std::mutex g_mutex;
std::condition_variable g_wake;
bool g_stop = false;
std::thread g_thread;

void Run() {
  uint32_t font_name = UINT32_MAX, multifont_name = UINT32_MAX, font = 0;
  std::vector<any360::gfx::GlyphPage> shown;
  bool reported = false;
  std::unique_lock lock(g_mutex);
  while (!g_stop) {
    // Twice a second: cheap while the font stays where it was.
    g_wake.wait_for(lock, std::chrono::milliseconds(500));
    if (g_stop) break;
    if (font_name == UINT32_MAX) font_name = FindName("UI_Fonts_XboxButtons");
    if (multifont_name == UINT32_MAX) multifont_name = FindName("MultiFont");
    if (font_name == UINT32_MAX || multifont_name == UINT32_MAX) continue;  // the packages not loaded yet
    if (font && U32(font + kObjName) != font_name) font = 0;  // gone (collected, reloaded): found again
    if (!font) font = FindObject(font_name, multifont_name);
    std::vector<any360::gfx::GlyphPage> pages = font ? ReadFont(font) : std::vector<any360::gfx::GlyphPage>{};
    if (SamePages(pages, shown)) continue;
    size_t cells = 0;
    for (const auto& p : pages) cells += p.cells.size();
    if (!reported || pages.empty() != shown.empty()) {
      REXLOG_INFO("Mirror's Edge glyphs: UI_Fonts_XboxButtons {}: {} cells on {} pages", font ? "found" : "gone", cells,
                  pages.size());
      reported = true;
    }
    shown = pages;
    any360::host::rexglue::SetGlyphPages(std::move(pages));
  }
}

}  // namespace

void StartGlyphAdapter() {
  rex::Runtime* runtime = rex::Runtime::instance();
  if (!runtime || !runtime->memory() || g_thread.joinable()) return;
  g_base = runtime->memory()->virtual_membase();
  g_stop = false;
  g_thread = std::thread(Run);
}

void StopGlyphAdapter() {
  {
    std::lock_guard lock(g_mutex);
    g_stop = true;
  }
  g_wake.notify_all();
  if (g_thread.joinable()) g_thread.join();
}

}  // namespace mirrorsedge
