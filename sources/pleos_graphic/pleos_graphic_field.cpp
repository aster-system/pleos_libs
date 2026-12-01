//******************
//
// pleos_graphic.h
//
//******************
// Presentation :
//
// PLEOS, by Aster System, is a project which aims education.
// By using the power of SCLS and other Aster System's tools, we created  this.
// We want to make education easier for everyone (teachers, as students and pupils).
// The software is made in french, because the main goal is France educational system.
// For more information, see : https://aster-system.github.io/aster-system/projects/pleos.html.
//
// This file contains the source code of pleos_graphic.h.
//
//******************
//
// License (GPL V3.0) :
//
// Copyright (C) 2024 by Aster System, Inc. <https://aster-system.github.io/aster-system/>
// This file is part of PLEOS.
// PLEOS is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
// PLEOS is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.
// You should have received a copy of the GNU General Public License along with PLEOS. If not, see <https://www.gnu.org/licenses/>.
//

// Include pleos_graphic.h
#include "../../pleos_graphic.h"

// The namespace "pleos" is used to simplify the all.
namespace pleos {

    //******************
	// Graphic Field
	//******************

    // Graphic constructor
    Graphic::Graphic_Field::Graphic_Field(std::weak_ptr<Graphic> graphic_base):Graphic_Base_Object(graphic_base){}

    // Draws the object on an image
    scls::Point_2D new_position_from_field_2d_euler(double object_x, double object_y, scls::Formula_Base_Field* formula_x, scls::Formula_Base_Field* formula_y, double delta_time) {
    	// Get the needed vector
    	scls::Double object_x_d = object_x;scls::Double object_y_d = object_y;
    	scls::Fraction current_value_x = formula_x->replace_unknowns_formula("x", &object_x_d).get()->replace_unknowns_formula("y", &object_y_d).get()->value_to_double();
    	scls::Fraction current_value_y = formula_y->replace_unknowns_formula("x", &object_x_d).get()->replace_unknowns_formula("y", &object_y_d).get()->value_to_double();

    	// Return it
    	return scls::Point_2D(object_x + current_value_x.to_double() * delta_time, object_y + current_value_y.to_double() * delta_time);
    }
	void Graphic::Graphic_Field::draw_on_image(std::shared_ptr<scls::__Image_Base> image) {
		// Handle the formulas
		std::shared_ptr<scls::Formula_Base_Template<scls::Double>> final_formula_x;
		std::shared_ptr<scls::Formula_Base_Template<scls::Double>> final_formula_y;
		if(environment() != 0){final_formula_x = a_formula_x.get()->replace_unknowns(environment()->unknowns());}
		else{final_formula_x = a_formula_x.get()->clone();}
		if(environment() != 0){final_formula_y = a_formula_y.get()->replace_unknowns(environment()->unknowns());}
		else{final_formula_y = a_formula_y.get()->clone();}

		// Points
		if(a_arrows_starts.size() == 0 && false) {
			int points_size = std::ceil(std::max(image.get()->width(), image.get()->height()) * std::sqrt(2.0) * 2.0);
			a_arrows_starts = scls::points_grid(points_size, points_size);
			if(image.get()->width() > image.get()->height()) {
                for(std::size_t i = 0;i<a_arrows_starts.size();i++){
                    a_arrows_starts[i].set_x(a_arrows_starts.at(i).x() - (points_size - image.get()->width()) / 2.0);
                    a_arrows_starts[i].set_y(a_arrows_starts.at(i).y() - (image.get()->width() - image.get()->height()) / 2.0);
                }
			}
			else{
                for(std::size_t i = 0;i<a_arrows_starts.size();i++){
                    a_arrows_starts[i].set_x(a_arrows_starts.at(i).x() - (points_size - image.get()->height()) / 2.0);
                    a_arrows_starts[i].set_y(a_arrows_starts.at(i).y() - (points_size - image.get()->width()) / 2.0);
                }
			}
		}
		else if(a_arrows_starts.size() == 0) {a_arrows_starts = scls::points_grid(image.get()->width(), image.get()->height());}

		// Draw the field
		scls::vector_field_2d(image, std::vector<scls::Formula_Base_Template<scls::Double>*>(1, final_formula_x.get()), std::vector<scls::Formula_Base_Template<scls::Double>*>(1, final_formula_y.get()), graphic_base(), a_arrows_color, a_arrows_width, a_arrows_starts);
	}

	// Function called to update the circle
    int Graphic::Graphic_Field::update(double used_delta_time){
        int n = Graphic_Base_Object::update(used_delta_time);

        // Movement
        bool use_movement = false;
        if(use_movement) {
            for(std::size_t i = 0;i<a_arrows_starts.size();i++) {
                double current_x = graphic_base()->canonical_x_to_base_x(a_arrows_starts.at(i).x());
                double current_y = graphic_base()->canonical_y_to_base_y(a_arrows_starts.at(i).y());
                a_arrows_starts[i] = new_position_from_field_2d_euler(current_x, current_y, a_formula_x.get(), a_formula_y.get(), used_delta_time * 0.4);
                a_arrows_starts[i] = scls::Point_2D(graphic_base()->base_x_to_canonical_x(a_arrows_starts.at(i).x()), graphic_base()->base_y_to_canonical_y(a_arrows_starts.at(i).y()));
            }
        }

        return n;
    }

    //******************
    // Graphic Scalar Field
    //******************

    // Graphic constructor
    Graphic::Graphic_Scalar_Field::Graphic_Scalar_Field(std::weak_ptr<Graphic> graphic_base):Graphic_Base_Object(graphic_base){}

    // Draws the object on an image
    void Graphic::Graphic_Scalar_Field::draw_on_image(std::shared_ptr<scls::__Image_Base> image) {
		// Handle the formulas
		std::shared_ptr<scls::Formula_Base_Template<scls::Double>> final_formula;
		if(environment() != 0){final_formula = a_formula.get()->replace_unknowns(environment()->unknowns());}
		else{final_formula = a_formula.get()->clone();}

		// Draw the field
        scls::scalar_field_2d_colored(image, final_formula.get(), graphic_base());
    }

	// Function called to update the circle
    int Graphic::Graphic_Scalar_Field::update(double used_delta_time){
        int n = Graphic_Base_Object::update(used_delta_time);
        return n;
    }
}
