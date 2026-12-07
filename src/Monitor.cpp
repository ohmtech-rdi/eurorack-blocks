/*****************************************************************************

      Monitor.cpp
      Copyright (c) 2026 Raphael DINGE

*Tab=3***********************************************************************/



/*\\\ INCLUDE FILES \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

#include "erb/Monitor.h"

#if (erb_MONITOR) && defined (erb_TARGET_DAISY)

#include "erb/detail/Sdram.h"

#include <algorithm>

#include <cstring>



/*\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

namespace erb
{



/*
==============================================================================
Name : init
==============================================================================
*/

void  Monitor::init ()
{
   Rtt::use ().init ();
   CycleCounter::init ();
   RttProtocol::use ().init ();

   register_command (
      RttProtocol::fourcc ("load"), nullptr, &Monitor::command_load
   );

   register_command (
      RttProtocol::fourcc ("prof"), nullptr, &Monitor::command_prof
   );

   register_command (
      RttProtocol::fourcc ("cptc"), nullptr, &Monitor::command_cptc
   );
}



/*
==============================================================================
Name : idle
==============================================================================
*/

void  Monitor::idle ()
{
   auto & profiler = Profiler::use ();

   // profiler window done: dump incrementally
   // (a few lines per pass, the up ring is small)
   if (_prof_pending && ! profiler.window_running ())
   {
      constexpr std::size_t lines_per_pass = 12;

      const auto nbr_nodes = profiler.nbr_nodes ();
      const auto end = std::min (nbr_nodes, _prof_dump_pos + lines_per_pass);

      for (; _prof_dump_pos < end ; ++_prof_dump_pos)
      {
         const auto label = profiler.node_label (_prof_dump_pos);
         Rtt::use ().printf ("prof %u %c%c%c%c %ld %lu\n",
            unsigned (_prof_dump_pos),
            char (label), char (label >> 8),
            char (label >> 16), char (label >> 24),
            static_cast <long> (profiler.node_parent (_prof_dump_pos)),
            static_cast <unsigned long> (profiler.node_cycles (_prof_dump_pos))
         );
      }

      if (_prof_dump_pos >= nbr_nodes)
      {
         for (std::size_t i = 0 ; i < Profiler::MaxNbrProbes ; ++i)
         {
            if (profiler.probe_count (i) == 0) continue;
            Rtt::use ().printf ("probp %u %lu %lu\n",
               unsigned (i),
               static_cast <unsigned long> (profiler.probe_cycles (i)),
               static_cast <unsigned long> (profiler.probe_count (i))
            );
         }

         Rtt::use ().printf ("ok prof blocks=%lu nodes=%lu truncated=%d\n",
            static_cast <unsigned long> (profiler.blocks_done ()),
            static_cast <unsigned long> (nbr_nodes),
            int (profiler.truncated ())
         );
         _prof_pending = false;
         _prof_dump_pos = 0;
      }
   }

   if (_capture_state.load (std::memory_order_acquire) == CaptureState::Recorded)
   {
      dump_capture ();
   }

   RttProtocol::use ().idle ();
}



/*
==============================================================================
Name : register_command
==============================================================================
*/

bool  Monitor::register_command (std::uint32_t cmd, void * ctx, RttProtocol::CommandHandler handler)
{
   return RttProtocol::use ().register_command (cmd, ctx, handler);
}



/*
==============================================================================
Name : register_stream
==============================================================================
*/

bool  Monitor::register_stream (std::uint32_t cmd, void * ctx, RttProtocol::StreamHandler handler)
{
   return RttProtocol::use ().register_stream (cmd, ctx, handler);
}



/*
==============================================================================
Name : command_load
   Audio callback load since the previous 'load' query (or since init).
   All numbers are CPU cycles, the block budget is the measured average
   enter-to-enter period, so the host needs no configuration knowledge.
==============================================================================
*/

void  Monitor::command_load (void * /* ctx */, std::span <const std::uint8_t> /* payload */)
{
   auto & self = use ();

   const auto busy_max = self._busy_max;
   const auto busy_sum = self._busy_sum;
   const auto period_sum = self._period_sum;
   const auto count = self._block_count;

   self._load_reset = 1;

   if (count == 0)
   {
      Rtt::use ().printf ("err load no blocks\n");
      return;
   }

   Rtt::use ().printf ("ok load blocks=%lu busy_max=%lu busy_avg=%lu period_avg=%lu\n",
      static_cast <unsigned long> (count),
      static_cast <unsigned long> (busy_max),
      static_cast <unsigned long> (busy_sum / count),
      static_cast <unsigned long> (period_sum / count)
   );
}



/*
==============================================================================
Name : command_prof
   Payload: [u32 nbr_blocks]. Starts a profiler window. The dump follows
   incrementally from idle once the window completes.
==============================================================================
*/

void  Monitor::command_prof (void * /* ctx */, std::span <const std::uint8_t> payload)
{
   auto & self = use ();

   if (payload.size () != 4)
   {
      Rtt::use ().printf ("err prof payload\n");
      return;
   }

   std::uint32_t nbr_blocks = 0;
   std::memcpy (&nbr_blocks, payload.data (), 4);

   if (!Profiler::use ().start (nbr_blocks))
   {
      Rtt::use ().printf ("err prof start (blocks=%lu, running=%d)\n",
         static_cast <unsigned long> (nbr_blocks),
         int (Profiler::use ().window_running ())
      );
      return;
   }

   self._prof_pending = true;
   self._prof_dump_pos = 0;
   Rtt::use ().printf ("ok prof started blocks=%lu\n",
      static_cast <unsigned long> (nbr_blocks)
   );
}



/*
==============================================================================
Name : command_cptc
   Capture control.
   - No payload: lists the registered controls
      'cptc control <index> <name>' (each control)
      'ok cptc controls=<n> rate=<blocks per second>'
   - Payload [u32 nbr_blocks][u8 index]...:
   Records indexed controls for 'nbr_blocks'. The dump follows from idle
   once recorded.
==============================================================================
*/

void  Monitor::command_cptc (void * /* ctx */, std::span <const std::uint8_t> payload)
{
   auto & self = use ();
   auto & rtt = Rtt::use ();

   if (payload.empty ())
   {
      for (std::size_t i = 0 ; i < self._nbr_capture_controls ; ++i)
      {
         rtt.printf ("cptc control %u %s\n",
            unsigned (i), self._capture_controls [i].name_0
         );
      }

      rtt.printf ("ok cptc controls=%u rate=%u\n",
         unsigned (self._nbr_capture_controls),
         unsigned (erb_SAMPLE_RATE / erb_BUFFER_SIZE)
      );
      return;
   }

   if (payload.size () < 5 || payload.size () - 4 > MaxNbrCaptureSelected)
   {
      rtt.printf ("err cptc payload (1 to %u controls)\n", unsigned (MaxNbrCaptureSelected));
      return;
   }

   if (self._capture_state.load (std::memory_order_acquire) != CaptureState::Idle)
   {
      rtt.printf ("err cptc busy\n");
      return;
   }

   std::uint32_t nbr_blocks = 0;
   std::memcpy (&nbr_blocks, payload.data (), 4);

   const auto indices = payload.subspan (4);
   const std::size_t max_nbr_values = CaptureSize / sizeof (float);

   if (nbr_blocks == 0 || std::size_t (nbr_blocks) * indices.size () > max_nbr_values)
   {
      rtt.printf ("err cptc blocks (1 to %lu for %u controls)\n",
         static_cast <unsigned long> (max_nbr_values / indices.size ()),
         unsigned (indices.size ())
      );
      return;
   }

   for (const auto index : indices)
   {
      if (index >= self._nbr_capture_controls)
      {
         rtt.printf ("err cptc control %u\n", unsigned (index));
         return;
      }
   }

   if (self._capture == nullptr)
   {
      self._capture = static_cast <float *> (
         Sdram::allocate_bytes_nullptr_on_error (CaptureSize)
      );

      if (self._capture == nullptr)
      {
         rtt.printf ("err cptc memory (%lu B of SDRAM)\n",
            static_cast <unsigned long> (CaptureSize)
         );
         return;
      }
   }

   for (std::size_t i = 0 ; i < indices.size () ; ++i)
   {
      self._capture_selected [i] = self._capture_controls [indices [i]].data;
   }
   self._nbr_capture_selected = indices.size ();
   self._capture_nbr_values = std::size_t (nbr_blocks) * indices.size ();
   self._capture_pos = 0;
   self._capture_dump_pos = 0;

   // the setup visible to the audio thread before it starts recording
   self._capture_state.store (CaptureState::Recording, std::memory_order_release);

   rtt.printf ("ok cptc started blocks=%lu controls=%u\n",
      static_cast <unsigned long> (nbr_blocks),
      unsigned (indices.size ())
   );
}



/*
==============================================================================
Name : dump_capture
   Idle thread, once recorded: 'cptc <first value index> <hex values>'
   lines, the values interleaved in the selection's order, each its float's
   32 bits as 8 hex digits. A line is written only when the up ring has
   room for it plus a headroom for the module's own lines (eg. heartbeat, log)
   so that the dump never crowds them out.
==============================================================================
*/

void  Monitor::dump_capture ()
{
   auto & rtt = Rtt::use ();

   constexpr std::size_t values_per_line = 16;
   constexpr std::size_t max_line_size = 16 + values_per_line * 8;

   // what the dump leaves in the ring for the module's own lines
   constexpr std::size_t headroom = 256;
   constexpr std::size_t lines_per_pass = 16;
   constexpr char digits [] = "0123456789abcdef";

   for (std::size_t line = 0 ; line < lines_per_pass ; ++line)
   {
      if (_capture_dump_pos >= _capture_nbr_values) break;
      if (rtt.free_up_size () < max_line_size + headroom) return;

      const auto end = std::min (_capture_nbr_values, _capture_dump_pos + values_per_line);

      char hex [values_per_line * 8 + 1];
      std::size_t len = 0;

      for (auto i = _capture_dump_pos ; i < end ; ++i)
      {
         std::uint32_t bits = 0;
         std::memcpy (&bits, &_capture [i], 4);

         for (int shift = 28 ; shift >= 0 ; shift -= 4)
         {
            hex [len++] = digits [(bits >> shift) & 0xf];
         }
      }
      hex [len] = '\0';

      rtt.printf ("cptc %lu %s\n",
         static_cast <unsigned long> (_capture_dump_pos), hex
      );

      _capture_dump_pos = end;
   }

   if (_capture_dump_pos < _capture_nbr_values) return;
   if (rtt.free_up_size () < 80 + headroom) return;

   rtt.printf ("ok cptc blocks=%lu controls=%u\n",
      static_cast <unsigned long> (_capture_nbr_values / _nbr_capture_selected),
      unsigned (_nbr_capture_selected)
   );

   _capture_state.store (CaptureState::Idle, std::memory_order_release);
}



}  // namespace erb

#endif   // erb_MONITOR && erb_TARGET_DAISY
