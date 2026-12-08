/*****************************************************************************

      StagePotTakeOver.hpp
      Copyright (c) 2026 Raphael DINGE

*Tab=3***********************************************************************/



#pragma once



/*\\\ INCLUDE FILES \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

#include <algorithm>
#include <cmath>



namespace erb
{



/*\\\ PUBLIC \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

/*
==============================================================================
Name : ctor
==============================================================================
*/

StagePotTakeOver::StagePotTakeOver ()
:  StagePotTakeOver (Setup {})
{
}



/*
==============================================================================
Name : ctor
==============================================================================
*/

StagePotTakeOver::StagePotTakeOver (const Setup & setup)
:  _change_detector (setup.change_threshold)
,  _catch_up_tolerance (setup.catch_up_tolerance)
{
}



/*
==============================================================================
Name : process
==============================================================================
*/

float StagePotTakeOver::process (float x, float raw)
{
   _change_detector.process (x, raw);

   if (_change_detector.changed () && _mode == Mode::Latch) _holding = false;

   if (_holding && _mode == Mode::CatchUp)
   {
      // pot crossed held value since last 'process', or within tolerance
      const bool crossed = (x >= _held) != (_pot >= _held);
      const bool caught_up = std::abs (x - _held) <= _catch_up_tolerance;

      if (crossed || caught_up) _holding = false;
   }

   _pot = x;

   if (!_holding) return x;

   switch (_mode)
   {
   case Mode::Latch:
      return _held;

   case Mode::Relative:
      return std::clamp (_held + x - _pot_at_hold, 0.f, 1.f);

   case Mode::Override:
      return x;

   case Mode::CatchUp:
      return _held;
   }

   return x;
}



/*
==============================================================================
Name : changed
==============================================================================
*/

bool  StagePotTakeOver::changed () const
{
   return _change_detector.changed ();
}



/*
==============================================================================
Name : hold
==============================================================================
*/

void  StagePotTakeOver::hold (float value, Mode mode)
{
   _held = value;
   _pot_at_hold = _pot;
   _mode = mode;
   _holding = true;
}



/*
==============================================================================
Name : release
==============================================================================
*/

void  StagePotTakeOver::release ()
{
   _holding = false;
}



/*\\\ PROTECTED \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/



/*\\\ PRIVATE \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/



}  // namespace erb



/*\\\ EOF \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/
