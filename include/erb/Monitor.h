/*****************************************************************************

      Monitor.h
      Copyright (c) 2026 Raphael DINGE

*Tab=3***********************************************************************/



#pragma once



/*\\\ INCLUDE FILES \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

#include "erb/config.h"

#if (erb_MONITOR) && defined (erb_TARGET_DAISY)

#include "erb/CycleCounter.h"
#include "erb/Profiler.h"
#include "erb/Rtt.h"
#include "erb/RttProtocol.h"

#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>



namespace erb
{



class Monitor
{

/*\\\ PUBLIC \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

public:
   static inline Monitor &
                  use ();

   void           init ();
   void           idle ();

   inline void    audio_enter ();
   inline void    audio_exit ();

   bool           register_command (std::uint32_t cmd, void * ctx, RttProtocol::CommandHandler handler);
   bool           register_stream (std::uint32_t cmd, void * ctx, RttProtocol::StreamHandler handler);

   template <typename Control>
   inline bool    register_capture_control (const char * name_0, const Control & control);

   template <typename... Args>
   inline void    printf (const char * format_0, Args... args);



/*\\\ PROTECTED \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

protected:
                  Monitor () = default;



/*\\\ PRIVATE \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

private:
   static void    command_load (void * ctx, std::span <const std::uint8_t> payload);
   static void    command_prof (void * ctx, std::span <const std::uint8_t> payload);
   static void    command_cptc (void * ctx, std::span <const std::uint8_t> payload);

   inline void    record_capture ();
   void           dump_capture ();

   // load meter, audio thread writes / idle thread reads whole words
   std::uint32_t  _enter_time = 0;
   std::uint32_t  _last_enter_time = 0;
   volatile std::uint32_t
                  _busy_max = 0;
   volatile std::uint32_t
                  _busy_sum = 0;
   volatile std::uint32_t
                  _period_sum = 0;
   volatile std::uint32_t
                  _block_count = 0;
   volatile std::uint32_t
                  _load_reset = 0;

   // prof: incremental dump state (paced so the up ring never overflows)
   bool           _prof_pending = false;
   std::size_t    _prof_dump_pos = 0;

   // cptc: selected controls in SDRAM buffer. idle thread dumps it
   static constexpr std::size_t
                  CaptureSize = 256 * 1024;
   static constexpr std::size_t
                  MaxNbrCaptureControls = 64;
   static constexpr std::size_t
                  MaxNbrCaptureSelected = 16;

   enum class CaptureState : std::uint32_t { Idle, Recording, Recorded };

   struct CaptureControl
   {
      const char *   name_0 = nullptr;
      const float *  data = nullptr;
   };

   std::array <CaptureControl, MaxNbrCaptureControls>
                  _capture_controls = {};
   std::size_t    _nbr_capture_controls = 0;

   float *        _capture = nullptr;
   std::array <const float *, MaxNbrCaptureSelected>
                  _capture_selected = {};
   std::size_t    _nbr_capture_selected = 0;
   std::size_t    _capture_nbr_values = 0;  // blocks x selected controls
   std::size_t    _capture_pos = 0;         // values recorded
   std::size_t    _capture_dump_pos = 0;    // values dumped
   std::atomic <CaptureState>
                  _capture_state = CaptureState::Idle;



/*\\\ FORBIDDEN MEMBER FUNCTIONS \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

                  Monitor (const Monitor & rhs) = delete;
                  Monitor (Monitor && rhs) = delete;
   Monitor &      operator = (const Monitor & rhs) = delete;
   Monitor &      operator = (Monitor && rhs) = delete;
};



}  // namespace erb



#include "erb/Monitor.hpp"

#endif   // erb_MONITOR && erb_TARGET_DAISY
