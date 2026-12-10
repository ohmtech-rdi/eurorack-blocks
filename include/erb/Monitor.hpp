/*****************************************************************************

      Monitor.hpp
      Copyright (c) 2026 Raphael DINGE

*Tab=3***********************************************************************/



#pragma once



/*\\\ INCLUDE FILES \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/



namespace erb
{



/*
==============================================================================
Name : use
==============================================================================
*/

Monitor &   Monitor::use ()
{
   static Monitor instance;
   return instance;
}



/*
==============================================================================
Name : audio_enter
==============================================================================
*/

void  Monitor::audio_enter ()
{
   const auto now = CycleCounter::now ();

   if (_load_reset != 0)
   {
      _busy_max = 0;
      _busy_sum = 0;
      _period_sum = 0;
      _block_count = 0;
      _load_reset = 0;
   }
   else if (_last_enter_time != 0)
   {
      _period_sum = _period_sum + (now - _last_enter_time);
   }

   _last_enter_time = now;
   _enter_time = now;

   RttProtocol::use ().isr_pump ();
}



/*
==============================================================================
Name : audio_exit
==============================================================================
*/

void  Monitor::audio_exit ()
{
   const auto busy = CycleCounter::now () - _enter_time;

   if (busy > _busy_max) _busy_max = busy;
   _busy_sum = _busy_sum + busy;
   _block_count = _block_count + 1;

   Profiler::use ().block_tick ();

   if (_capture_state.load (std::memory_order_acquire) == CaptureState::Recording)
   {
      record_capture ();
   }
}



/*
==============================================================================
Name : register_capture_control
==============================================================================
*/

template <typename Control>
bool  Monitor::register_capture_control (const char * name_0, const Control & control)
{
   if (_nbr_capture_controls >= MaxNbrCaptureControls) return false;

   _capture_controls [_nbr_capture_controls] = {
      .name_0 = name_0,
      .data = &control.impl_data,
   };
   ++_nbr_capture_controls;

   return true;
}



/*
==============================================================================
Name : record_capture
Note :
   Audio thread after 'process'. Values as coming out from the board
   (with potential transformations like inversions)
==============================================================================
*/

void  Monitor::record_capture ()
{
   for (std::size_t i = 0 ; i < _nbr_capture_selected ; ++i)
   {
      _capture [_capture_pos] = *_capture_selected [i];
      ++_capture_pos;
   }

   if (_capture_pos >= _capture_nbr_values)
   {
      _capture_state.store (CaptureState::Recorded, std::memory_order_release);
   }
}



/*
==============================================================================
Name : printf
==============================================================================
*/

template <typename... Args>
void  Monitor::printf (const char * format_0, Args... args)
{
   Rtt::use ().printf (format_0, args...);
}



}  // namespace erb



/*\\\ EOF \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/
