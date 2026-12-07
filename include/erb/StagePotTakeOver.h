/*****************************************************************************

      StagePotTakeOver.h
      Copyright (c) 2026 Raphael DINGE

*Tab=3***********************************************************************/



#pragma once



/*\\\ INCLUDE FILES \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

#include "erb/StageChangeDetector.h"

#include <cstdint>



namespace erb
{



class StagePotTakeOver
{

/*\\\ PUBLIC \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

public:
   enum class Mode : std::uint8_t
   {
      // the held value until the pot moves then the pot
      Latch = 0,

      // the held value plus how far the pot moved since 'hold'
      Relative,

      // held value ignored
      Override,

      // the held value until the pot crosses it then the pot
      CatchUp,
   };

   struct Setup
   {
      float       change_threshold = 0.01f; // over, latch release
      float       catch_up_tolerance = 0.001f; // within, catch up release
   };

   inline         StagePotTakeOver ();
   inline         StagePotTakeOver (const Setup & setup);
                  StagePotTakeOver (const StagePotTakeOver & rhs) = default;
                  ~StagePotTakeOver () = default;

   inline float   process (float x, float raw);
   inline bool    changed () const;

   inline void    hold (float value, Mode mode);
   inline void    release ();



/*\\\ PROTECTED \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

protected:



/*\\\ PRIVATE \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

private:
   StageChangeDetector
                  _change_detector;
   const float    _catch_up_tolerance;

   float          _pot = 0.f; // conditioned (ie not raw)
   float          _held = 0.f;
   float          _pot_at_hold = 0.f;
   bool           _holding = false;
   Mode           _mode = Mode::Latch;



/*\\\ FORBIDDEN MEMBER FUNCTIONS \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

private:
   StagePotTakeOver &
                  operator = (const StagePotTakeOver & rhs) = delete;
   StagePotTakeOver &
                  operator = (StagePotTakeOver && rhs) = delete;
   bool           operator == (const StagePotTakeOver & rhs) const = delete;
   bool           operator != (const StagePotTakeOver & rhs) const = delete;



}; // class StagePotTakeOver



}  // namespace erb



#include "erb/StagePotTakeOver.hpp"



/*\\\ EOF \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/
