/*****************************************************************************

      TestParameter.cpp
      Copyright (c) 2026 Raphael DINGE

*Tab=3***********************************************************************/



/*\\\ INCLUDE FILES \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

#include "TestParameter.h"

#include "test.h"

#include "erb/ControlConditioner.h"
#include "erb/Parameter.h"
#include "erb/ParameterFormulas.h"
#include "erb/StageCalibration.h"
#include "erb/StageChangeDetector.h"
#include "erb/StageDeadZone.h"
#include "erb/StageLp1.h"
#include "erb/StageLp4.h"
#include "erb/StagePotTakeOver.h"
#include "erb/dsp/Biquad2x.h"
#include "erb/dsp/OnePole.h"

#include <cmath>
#include <numbers>



namespace
{

constexpr std::size_t ControlRate = erb_SAMPLE_RATE / erb_BUFFER_SIZE;

struct Affine
{
   float          factor = 1.f;
   float          offset = 0.f;
};

struct Add
{
   float          value;
   float          process (float x) const { return x + value; }
};

struct Mul
{
   float          value;
   float          process (float x) const { return x * value; }
};

// a stage watching the raw value
struct AddRaw
{
   float          process (float x, float raw) const { return x + raw; }
};

// a formula with a state
struct Scaled
{
   const float &  scale;

   float          operator () (const auto & cv) const
   {
      return cv * scale;
   }
};

// a control: no copy, converts to float
struct Control
{
   float          value = 0.f;
                  operator float () const { return value; }

                  Control () = default;
                  Control (const Control &) = delete;
};

// amplitude of the steady-state response of 'stage' to a unit sine at
// 'freq_hz', the stage running at the control rate; 'freq_hz' must give a
// whole number of periods in one second
template <typename Stage>
float amplitude (Stage & stage, float freq_hz)
{
   const double w = 2.0 * std::numbers::pi * double (freq_hz) / double (ControlRate);

   // settle
   for (std::size_t i = 0 ; i < ControlRate ; ++i)
   {
      stage.process (float (std::sin (w * double (i))));
   }

   double in_phase = 0.0;
   double quadrature = 0.0;

   for (std::size_t i = ControlRate ; i < 2 * ControlRate ; ++i)
   {
      const double y = double (stage.process (float (std::sin (w * double (i)))));
      in_phase += y * std::sin (w * double (i));
      quadrature += y * std::cos (w * double (i));
   }

   return float (2.0 * std::hypot (in_phase, quadrature) / double (ControlRate));
}

}  // namespace



/*\\\ PUBLIC \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

/*
==============================================================================
Name : run
==============================================================================
*/

void  TestParameter::run ()
{
   run_stage_calibration ();
   run_stage_dead_zone ();
   run_stage_change_detector ();
   run_one_pole ();
   run_biquad_2x ();
   run_stage_lp1 ();
   run_stage_lp4 ();
   run_stage_pot_take_over_latch ();
   run_stage_pot_take_over_relative ();
   run_stage_pot_take_over_override ();
   run_stage_pot_take_over_catch_up ();
   run_control_conditioner ();
   run_parameter ();
   run_parameter_formula_state ();
}



/*\\\ PROTECTED \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/



/*\\\ PRIVATE \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

/*
==============================================================================
Name : run_stage_calibration
==============================================================================
*/

void  TestParameter::run_stage_calibration ()
{
   erb::StageCalibration calibration;

   // identity until 'calibrate'
   erb_TEST (calibration.process (0.75f) == 0.75f);

   calibration.calibrate (2.f, 0.5f);
   erb_TEST (calibration.process (1.f) == 2.5f);
}



/*
==============================================================================
Name : run_stage_dead_zone
==============================================================================
*/

void  TestParameter::run_stage_dead_zone ()
{
   erb::StageDeadZone dead_zone {0.1f};

   erb_TEST (dead_zone.process (0.f) == 0.f);
   erb_TEST (dead_zone.process (0.05f) == 0.f);
   erb_TEST (dead_zone.process (-0.05f) == 0.f);
   erb_TEST (dead_zone.process (0.1f) == 0.f);
   erb_TEST (std::abs (dead_zone.process (0.55f) - 0.5f) < 1e-6f);
   erb_TEST (std::abs (dead_zone.process (-0.55f) + 0.5f) < 1e-6f);
   erb_TEST (std::abs (dead_zone.process (1.f) - 1.f) < 1e-6f);
   erb_TEST (std::abs (dead_zone.process (-1.f) + 1.f) < 1e-6f);
}



/*
==============================================================================
Name : run_stage_change_detector
==============================================================================
*/

void  TestParameter::run_stage_change_detector ()
{
   erb::StageChangeDetector detector;

   // passes the conditioned value, watches the raw one
   erb_TEST (detector.process (0.7f, 0.f) == 0.7f);
   erb_TEST (!detector.changed ());

   detector.process (0.f, 0.005f);
   erb_TEST (!detector.changed ());

   detector.process (0.f, 0.02f);
   erb_TEST (detector.changed ());

   // relative to the last change, not to the last value
   detector.process (0.f, 0.025f);
   erb_TEST (!detector.changed ());
   detector.process (0.f, 0.029f);
   erb_TEST (!detector.changed ());
   detector.process (0.f, 0.031f);
   erb_TEST (detector.changed ());
}



/*
==============================================================================
Name : run_one_pole
==============================================================================
*/

void  TestParameter::run_one_pole ()
{
   {
      // pass-through until 'set_lowpass'
      erb::OnePole one_pole;

      erb_TEST (one_pole.process (0.3f) == 0.3f);
      erb_TEST (one_pole.process (-0.7f) == -0.7f);
   }

   {
      erb::OnePole one_pole;
      one_pole.set_lowpass (float (ControlRate), 20.f);

      float y = 0.f;
      for (std::size_t i = 0 ; i < ControlRate ; ++i) y = one_pole.process (1.f);

      erb_TEST (std::abs (y - 1.f) < 1e-5f);
   }

   {
      // bilinear with prewarping: -3 dB exactly at the cutoff
      erb::OnePole one_pole;
      one_pole.set_lowpass (float (ControlRate), 20.f);
      const float amp = amplitude (one_pole, 20.f);

      erb_TEST (std::abs (amp - float (std::numbers::sqrt2 / 2.0)) < 1e-3f);
   }

   {
      // a second 'set_lowpass': the coefficients of a filter set once
      erb::OnePole one_pole;
      erb::OnePole reference;
      one_pole.set_lowpass (float (ControlRate), 20.f);
      one_pole.set_lowpass (float (ControlRate), 40.f);
      reference.set_lowpass (float (ControlRate), 40.f);

      for (std::size_t i = 0 ; i < 100 ; ++i)
      {
         const float x = float (i % 7) / 7.f;
         erb_TEST (one_pole.process (x) == reference.process (x));
      }

      // the state kept
      for (std::size_t i = 0 ; i < ControlRate ; ++i) one_pole.process (1.f);
      one_pole.set_lowpass (float (ControlRate), 20.f);
      erb_TEST (std::abs (one_pole.process (1.f) - 1.f) < 1e-5f);
   }
}



/*
==============================================================================
Name : run_biquad_2x
==============================================================================
*/

void  TestParameter::run_biquad_2x ()
{
   {
      // pass-through until 'set_lowpass'
      erb::Biquad2x biquad;

      erb_TEST (biquad.process (0.3f) == 0.3f);
      erb_TEST (biquad.process (-0.7f) == -0.7f);
   }

   {
      erb::Biquad2x biquad;
      biquad.set_lowpass (float (ControlRate), 231.f);

      float y = 0.f;
      for (std::size_t i = 0 ; i < ControlRate ; ++i) y = biquad.process (1.f);

      erb_TEST (std::abs (y - 1.f) < 1e-5f);
   }

   {
      // two sections of q 0.707: -3 dB each at the cutoff
      erb::Biquad2x biquad;
      biquad.set_lowpass (float (ControlRate), 231.f);
      const float amp = amplitude (biquad, 231.f);

      erb_TEST (std::abs (amp - 0.5f) < 1e-3f);
   }

   {
      // a second 'set_lowpass': the coefficients of a filter set once
      erb::Biquad2x biquad;
      erb::Biquad2x reference;
      biquad.set_lowpass (float (ControlRate), 231.f);
      biquad.set_lowpass (float (ControlRate), 100.f, 0.5f);
      reference.set_lowpass (float (ControlRate), 100.f, 0.5f);

      for (std::size_t i = 0 ; i < 100 ; ++i)
      {
         const float x = float (i % 7) / 7.f;
         erb_TEST (biquad.process (x) == reference.process (x));
      }

      // the states kept
      for (std::size_t i = 0 ; i < ControlRate ; ++i) biquad.process (1.f);
      biquad.set_lowpass (float (ControlRate), 231.f);
      erb_TEST (std::abs (biquad.process (1.f) - 1.f) < 1e-5f);
   }
}



/*
==============================================================================
Name : run_stage_lp1
==============================================================================
*/

void  TestParameter::run_stage_lp1 ()
{
   // a one-pole lowpass at the control rate
   erb::StageLp1 stage {20.f};
   erb::OnePole reference;
   reference.set_lowpass (float (ControlRate), 20.f);

   for (std::size_t i = 0 ; i < 100 ; ++i)
   {
      const float x = float (i % 7) / 7.f;
      erb_TEST (stage.process (x) == reference.process (x));
   }
}



/*
==============================================================================
Name : run_stage_lp4
==============================================================================
*/

void  TestParameter::run_stage_lp4 ()
{
   // two biquad lowpass sections at the control rate, q 0.707 by default
   erb::StageLp4 stage {231.f};
   erb::Biquad2x reference;
   reference.set_lowpass (float (ControlRate), 231.f, float (std::numbers::sqrt2 / 2.0));

   for (std::size_t i = 0 ; i < 100 ; ++i)
   {
      const float x = float (i % 7) / 7.f;
      erb_TEST (stage.process (x) == reference.process (x));
   }
}



/*
==============================================================================
Name : run_stage_pot_take_over_latch
==============================================================================
*/

void  TestParameter::run_stage_pot_take_over_latch ()
{
   using Mode = erb::StagePotTakeOver::Mode;

   erb::StagePotTakeOver take_over;

   // nothing held: the pot
   erb_TEST (take_over.process (0.3f, 0.3f) == 0.3f);
   erb_TEST (take_over.changed ());

   take_over.hold (0.8f, Mode::Latch);
   erb_TEST (take_over.process (0.3f, 0.3f) == 0.8f);
   erb_TEST (!take_over.changed ());

   // the raw pot moves less than the threshold: still held
   erb_TEST (take_over.process (0.305f, 0.305f) == 0.8f);

   // the raw pot moves: released, the pot from then on
   erb_TEST (take_over.process (0.32f, 0.32f) == 0.32f);
   erb_TEST (take_over.changed ());
   erb_TEST (take_over.process (0.32f, 0.32f) == 0.32f);

   take_over.hold (0.8f, Mode::Latch);
   take_over.release ();
   erb_TEST (take_over.process (0.32f, 0.32f) == 0.32f);
}



/*
==============================================================================
Name : run_stage_pot_take_over_relative
==============================================================================
*/

void  TestParameter::run_stage_pot_take_over_relative ()
{
   using Mode = erb::StagePotTakeOver::Mode;

   erb::StagePotTakeOver take_over;

   take_over.process (0.25f, 0.25f);

   // relative to the smoothed pot at 'hold'
   take_over.hold (0.5f, Mode::Relative);
   erb_TEST (take_over.process (0.25f, 0.25f) == 0.5f);
   erb_TEST (take_over.process (0.375f, 0.375f) == 0.625f);
   erb_TEST (take_over.process (0.f, 0.f) == 0.25f);

   // clamped
   erb_TEST (take_over.process (1.f, 1.f) == 1.f);

   take_over.release ();
   erb_TEST (take_over.process (0.375f, 0.375f) == 0.375f);
}



/*
==============================================================================
Name : run_stage_pot_take_over_override
==============================================================================
*/

void  TestParameter::run_stage_pot_take_over_override ()
{
   using Mode = erb::StagePotTakeOver::Mode;

   erb::StagePotTakeOver take_over;

   take_over.hold (0.8f, Mode::Override);
   erb_TEST (take_over.process (0.3f, 0.3f) == 0.3f);
}



/*
==============================================================================
Name : run_stage_pot_take_over_catch_up
==============================================================================
*/

void  TestParameter::run_stage_pot_take_over_catch_up ()
{
   using Mode = erb::StagePotTakeOver::Mode;

   {
      // from below: held while the pot moves, until it crosses the value
      erb::StagePotTakeOver take_over;
      take_over.process (0.2f, 0.2f);

      take_over.hold (0.6f, Mode::CatchUp);
      erb_TEST (take_over.process (0.2f, 0.2f) == 0.6f);
      erb_TEST (take_over.process (0.4f, 0.4f) == 0.6f);
      erb_TEST (take_over.changed ());
      erb_TEST (take_over.process (0.59f, 0.59f) == 0.6f);

      // crossed: released, the pot from then on
      erb_TEST (take_over.process (0.61f, 0.61f) == 0.61f);
      erb_TEST (take_over.process (0.5f, 0.5f) == 0.5f);
   }

   {
      // from above
      erb::StagePotTakeOver take_over;
      take_over.process (0.8f, 0.8f);

      take_over.hold (0.3f, Mode::CatchUp);
      erb_TEST (take_over.process (0.5f, 0.5f) == 0.3f);
      erb_TEST (take_over.process (0.29f, 0.29f) == 0.29f);
   }

   {
      // a fast turn jumping over the value in one block
      erb::StagePotTakeOver take_over;
      take_over.process (0.1f, 0.1f);

      take_over.hold (0.5f, Mode::CatchUp);
      erb_TEST (take_over.process (0.1f, 0.1f) == 0.5f);
      erb_TEST (take_over.process (0.9f, 0.9f) == 0.9f);
   }

   {
      // the pot already within the tolerance (0.001) of the value: released
      // at once
      erb::StagePotTakeOver take_over;
      take_over.process (0.5f, 0.5f);

      take_over.hold (0.5005f, Mode::CatchUp);
      erb_TEST (take_over.process (0.5f, 0.5f) == 0.5f);

      // just outside: held
      take_over.hold (0.502f, Mode::CatchUp);
      erb_TEST (take_over.process (0.5f, 0.5f) == 0.502f);

      take_over.release ();
      erb_TEST (take_over.process (0.5f, 0.5f) == 0.5f);
   }

   {
      // the pot coming within the tolerance: released before the crossing
      erb::StagePotTakeOver take_over;
      take_over.process (0.2f, 0.2f);

      take_over.hold (0.6f, Mode::CatchUp);
      erb_TEST (take_over.process (0.598f, 0.598f) == 0.6f);
      erb_TEST (take_over.process (0.5995f, 0.5995f) == 0.5995f);
   }

   {
      // the setup: a wider tolerance
      erb::StagePotTakeOver take_over {{.catch_up_tolerance = 0.05f}};
      take_over.process (0.5f, 0.5f);

      take_over.hold (0.53f, Mode::CatchUp);
      erb_TEST (take_over.process (0.5f, 0.5f) == 0.5f);
   }

   {
      // the setup: a wider change threshold, for 'Latch'
      erb::StagePotTakeOver take_over {{.change_threshold = 0.1f}};
      take_over.process (0.3f, 0.3f);

      take_over.hold (0.8f, Mode::Latch);
      erb_TEST (take_over.process (0.35f, 0.35f) == 0.8f);
      erb_TEST (take_over.process (0.45f, 0.45f) == 0.45f);
   }
}



/*
==============================================================================
Name : run_control_conditioner
==============================================================================
*/

void  TestParameter::run_control_conditioner ()
{
   {
      // stages in order
      erb::ControlConditioner <Add, Mul> add_mul {{1.f}, {2.f}};
      erb::ControlConditioner <Mul, Add> mul_add {{2.f}, {1.f}};

      add_mul.process (3.f);
      mul_add.process (3.f);

      erb_TEST (float (add_mul) == 8.f);
      erb_TEST (float (mul_add) == 7.f);

      static_assert (!erb::ControlConditioner <Add, Mul>::HasHold);
      erb_TEST (!add_mul.changed ());
   }

   {
      // the raw value, before the stages, to the stages watching it
      using Conditioner = erb::ControlConditioner <Add, AddRaw, Mul>;
      Conditioner conditioner {{1.f}, {}, {2.f}};

      // (3 + 1 + raw 3) * 2
      conditioner.process (3.f);
      erb_TEST (float (conditioner) == 14.f);
   }

   {
      // 'calibrate' to the stages that have it
      using Conditioner = erb::ControlConditioner <erb::StageCalibration, Add>;
      static_assert (Conditioner::HasCalibrate);
      static_assert (!erb::ControlConditioner <Add>::HasCalibrate);

      Conditioner conditioner {{}, {1.f}};

      conditioner.process (1.f);
      erb_TEST (float (conditioner) == 2.f);

      // 1 * 2 + 0.5 + 1
      conditioner.calibrate (2.f, 0.5f);
      conditioner.process (1.f);
      erb_TEST (float (conditioner) == 3.5f);
   }

   {
      // a pot conditioner, as the products declare it
      using Mode = erb::StagePotTakeOver::Mode;
      using Conditioner = erb::ControlConditioner <
         erb::StageCalibration, erb::StageLp1, erb::StagePotTakeOver
      >;
      static_assert (Conditioner::HasHold);

      Conditioner conditioner {{}, 20.f, {}};

      conditioner.process (0.5f);
      erb_TEST (conditioner.changed ());
      erb_TEST (float (conditioner) > 0.f);
      erb_TEST (float (conditioner) < 0.5f);

      conditioner.hold (0.9f, Mode::Latch);
      conditioner.process (0.5f);
      erb_TEST (float (conditioner) == 0.9f);
      erb_TEST (!conditioner.changed ());

      conditioner.release ();
      conditioner.process (0.5f);
      erb_TEST (float (conditioner) < 0.5f);
   }
}



/*
==============================================================================
Name : run_parameter
==============================================================================
*/

void  TestParameter::run_parameter ()
{
   using Mode = erb::StagePotTakeOver::Mode;

   using Pot = erb::ControlConditioner <erb::StageCalibration, erb::StagePotTakeOver>;
   using Cv = erb::ControlConditioner <erb::StageCalibration>;
   using Trim = erb::ControlConditioner <erb::StageCalibration, erb::StageDeadZone, erb::StageChangeDetector>;

   erb::Parameter <erb::FormulaPotCvTrim, Pot, Cv, Trim> parameter {
      {{}, {}}, Cv {erb::StageCalibration {}}, {{}, 0.1f, {}}
   };

   // controls, not copied
   Control pot;
   Control cv;
   Control trim;

   pot.value = 0.25f;
   cv.value = 0.5f;
   trim.value = 0.55f;
   parameter.process (pot, cv, trim);
   erb_TEST (std::abs (float (parameter) - 0.5f) < 1e-6f);
   erb_TEST (parameter.changed ());

   // clamped to 0..1
   cv.value = 1.f;
   trim.value = 1.f;
   parameter.process (pot, cv, trim);
   erb_TEST (float (parameter) == 1.f);
   erb_TEST (parameter.changed ());

   cv.value = -1.f;
   parameter.process (pot, cv, trim);
   erb_TEST (float (parameter) == 0.f);
   erb_TEST (!parameter.changed ());

   // a value instead of a control
   parameter.process (pot, -1.f, 0.f);
   erb_TEST (float (parameter) == 0.25f);
   erb_TEST (parameter.changed ());

   // 'hold' goes to the pot
   parameter.hold (0.75f, Mode::Latch);
   parameter.process (pot, -1.f, 0.f);
   erb_TEST (float (parameter) == 0.75f);

   parameter.release ();
   parameter.process (pot, -1.f, 0.f);
   erb_TEST (float (parameter) == 0.25f);

   // 'calibrate': one affine per conditioner, in order
   parameter.calibrate (
      Affine {.factor = 0.5f, .offset = 0.f},
      Affine {.factor = 1.f, .offset = 0.25f},
      Affine {}
   );

   // 0.25 * 0.5 + (0 + 0.25) * 1
   parameter.process (pot, 0.f, 1.f);
   erb_TEST (std::abs (float (parameter) - 0.375f) < 1e-6f);
}



/*
==============================================================================
Name : run_parameter_formula_state
==============================================================================
*/

void  TestParameter::run_parameter_formula_state ()
{
   using Cv = erb::ControlConditioner <Add>;

   float scale = 0.5f;
   erb::Parameter <Scaled, Cv> parameter {Scaled {scale}, Cv {{0.f}}};

   parameter.process (1.f);
   erb_TEST (float (parameter) == 0.5f);

   scale = 0.25f;
   parameter.process (1.f);
   erb_TEST (float (parameter) == 0.25f);
}



/*\\\ EOF \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/
