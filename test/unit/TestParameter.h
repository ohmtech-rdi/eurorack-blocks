/*****************************************************************************

      TestParameter.h
      Copyright (c) 2026 Raphael DINGE

*Tab=3***********************************************************************/



#pragma once



/*\\\ INCLUDE FILES \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/



class TestParameter
{

/*\\\ PUBLIC \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

public:
                  TestParameter () = default;
   virtual        ~TestParameter () = default;

   void           run ();



/*\\\ PROTECTED \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

protected:



/*\\\ PRIVATE \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

private:

   void           run_stage_calibration ();
   void           run_stage_dead_zone ();
   void           run_stage_change_detector ();
   void           run_one_pole ();
   void           run_biquad_2x ();
   void           run_stage_lp1 ();
   void           run_stage_lp4 ();
   void           run_stage_pot_take_over_latch ();
   void           run_stage_pot_take_over_relative ();
   void           run_stage_pot_take_over_override ();
   void           run_stage_pot_take_over_catch_up ();
   void           run_control_conditioner ();
   void           run_parameter ();
   void           run_parameter_formula_state ();



/*\\\ FORBIDDEN MEMBER FUNCTIONS \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

private:
                  TestParameter (const TestParameter & rhs) = delete;
                  TestParameter (TestParameter && rhs) = delete;
   TestParameter &
                  operator = (const TestParameter & rhs) = delete;
   TestParameter &
                  operator = (TestParameter && rhs) = delete;
   bool           operator == (const TestParameter & rhs) const = delete;
   bool           operator != (const TestParameter & rhs) const = delete;



}; // class TestParameter



/*\\\ EOF \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/
