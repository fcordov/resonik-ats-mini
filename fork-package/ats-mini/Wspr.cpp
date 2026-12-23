//
// RESONIK R11: WSPR window collection and decoding task. See Wspr.h.
//
#include "Common.h"
#include "Wspr.h"

#include <new>
#include <math.h>

#include <esp_heap_caps.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

using namespace Wspr;

static Cplx16 *buf[2] = { nullptr, nullptr };    // Baseband of two windows (PSRAM)
static Work *work = nullptr;                      // Scratch of the decoder (PSRAM)
static Decoder *decoder = nullptr;
static FrontEnd *front = nullptr;
static int cur = 0;                               // Buffer being collected
static int count = 0;                             // Baseband samples in it
static bool whole = false;                        // Collected from the very start of the window
static int openedRate = 0;
static WsprSpotFn onSpots = nullptr;

static TaskHandle_t task = nullptr;
static volatile bool busy = false;
static volatile int jobBuf = -1;
static uint32_t jobStart = 0, jobDial = 0;

// Waterfall: an average of the power spectrum of the baseband every 3.3 s
static int wfDone = 0;

static void yieldToOthers() { vTaskDelay(1); }

static void decodeTask(void *)
{
  static Spot spots[16];
  for(;;)
  {
    ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
    int b = jobBuf;
    if(b < 0 || !decoder || !work) { busy = false; continue; }
    int n = decoder->decode(buf[b], work, spots, 16, 40, 60000, 2);
    if(onSpots) onSpots(spots, n, jobStart, jobDial);
    jobBuf = -1;
    busy = false;
  }
}

bool wsprOpen(int rate, WsprSpotFn fn)
{
  onSpots = fn;
  if(buf[0] && openedRate == rate) return(true);
  if(!buf[0])
  {
    buf[0] = (Cplx16 *)heap_caps_calloc(WIN, sizeof(Cplx16), MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    buf[1] = (Cplx16 *)heap_caps_calloc(WIN, sizeof(Cplx16), MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    work = (Work *)heap_caps_malloc(sizeof(Work), MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    // The decoder and the filter are used in tight loops: internal RAM if there is room
    void *d = heap_caps_malloc(sizeof(Decoder), MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
    if(!d) d = heap_caps_malloc(sizeof(Decoder), MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    void *f = heap_caps_malloc(sizeof(FrontEnd), MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
    if(!f) f = heap_caps_malloc(sizeof(FrontEnd), MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    if(!buf[0] || !buf[1] || !work || !d || !f)
    {
      heap_caps_free(buf[0]); heap_caps_free(buf[1]); heap_caps_free(work); heap_caps_free(d); heap_caps_free(f);
      buf[0] = buf[1] = nullptr; work = nullptr;
      return(false);
    }
    decoder = new(d) Decoder();
    decoder->fineRounds = 1;
    decoder->yield = yieldToOthers;
    front = new(f) FrontEnd();
  }
  front->init(rate);
  openedRate = rate;
  if(!task) xTaskCreatePinnedToCore(decodeTask, "wspr", 12288, nullptr, 1, &task, 1);
  return(task != nullptr);
}

void wsprBegin(bool wholeWindow)
{
  if(!front) return;
  front->reset();
  count = 0;
  whole = wholeWindow;
  wfDone = 0;
}

void wsprFeed(const int16_t *s, uint32_t n)
{
  if(!front || !buf[cur] || count >= WIN) return;
  count += front->feed(s, (int)n, buf[cur] + count, WIN - count);
}

void wsprWindowDone(uint32_t windowStart, uint32_t dialHz)
{
  if(!front || !buf[cur]) return;
  bool ok = whole && count >= WIN - 8 && !busy;       // Complete, and the decoder free
  if(ok)
  {
    jobBuf = cur;
    jobStart = windowStart;
    jobDial = dialHz;
    busy = true;
    cur ^= 1;
    xTaskNotifyGive(task);
  }
  // A window that could not be decoded is simply collected over again
}

bool wsprBusy() { return(busy); }
int wsprCollected() { return(count); }

bool wsprWaterfallRow(uint8_t *row, int n)
{
  if(!decoder || !buf[cur]) return(false);
  int due = count / 1250;                 // One row for every 3.3 s of baseband
  if(due <= wfDone || count < 1250) return(false);
  wfDone = due;
  float acc[Work::BINS], one[Work::BINS];
  for(int k = 0 ; k < Work::BINS ; k++) acc[k] = 0;
  for(int a = 0 ; a < 4 ; a++)
  {
    int s = count - 256 - a * 300;
    if(s < 0) break;
    decoder->powerRow(buf[cur], s, one);
    for(int k = 0 ; k < Work::BINS ; k++) acc[k] += one[k];
  }
  // 1400..1600 Hz is baseband -68.3 .. +68.3 bins; level against the median
  float tmp[Work::BINS];
  memcpy(tmp, acc, sizeof(tmp));
  for(int i = 0 ; i <= Work::BINS / 2 ; i++)                // Partial sort for the median
    for(int j = i + 1 ; j < Work::BINS ; j++) if(tmp[j] < tmp[i]) { float t = tmp[i]; tmp[i] = tmp[j]; tmp[j] = t; }
  float med = tmp[Work::BINS / 2] + 1.0f;
  for(int x = 0 ; x < n ; x++)
  {
    float bin = -68.3f + 136.6f * x / (n - 1);
    int k = (int)lroundf(bin) + 72;
    float db = 10.0f * log10f((acc[k] + 1.0f) / med);       // Over the noise
    float v = (db + 3.0f) * (255.0f / 30.0f);               // -3 .. +27 dB
    row[x] = (uint8_t)(v < 0 ? 0 : v > 255 ? 255 : v);
  }
  return(true);
}
