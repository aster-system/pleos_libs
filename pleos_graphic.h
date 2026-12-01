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
// This file contains the graphic part of the PLEOS files.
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

#ifndef PLEOS_GRAPHIC
#define PLEOS_GRAPHIC

// Include SCLS Graphic Benoit
#include "pleos_mathematics.h"
#include <list>

// The namespace "pleos" is used to simplify the all.
namespace pleos {
    //******************
    //
    // Graphic handling
    //
    //******************

    extern int __line_number;
    class Graphic {
        // Class representating a graphic for one (or a lot) of functions
    public:

        //******************
        //
        // The Graphic_Base_Object class
        //
        //******************

        // Base object in a graphic
        class Graphic_Base_Object : public __Graphic_Object_Base{
            // Class representating the base of an object in a graphic
        public:
            // Graphic_Base_Object constructor
            Graphic_Base_Object(std::weak_ptr<Graphic> graphic_base):__Graphic_Object_Base(graphic_base.lock().get()->graphic_base_shared_ptr()),a_graphic(graphic_base){};
            virtual ~Graphic_Base_Object() = default;

            // Deletes the physic object
            void delete_physic_object();

            // Datas about the object
            int height_in_pixel() const {return (absolute_height() * pixel_by_case_y());};
            int width_in_pixel() const {return (absolute_width() * pixel_by_case_x());};

            // Getters and setters
            pleos::Text_Environment* environment() const {return graphic_base()->a_environment.get();};
            Graphic* graphic() const {return a_graphic.lock().get();};
            scls::_Window_Advanced_Struct* window_struct() const {return graphic()->window_struct();};

            //******************
            // Hierarchy functions
            //******************

            // Enables / disables physic
            virtual void disable_physic(){};
            virtual void enable_physic(){};

            // Updates the actions of the object
            virtual bool update_action(double used_delta_time, scls::Action* action, int& deleted_objects);
        protected:

            // Graphic base
            std::weak_ptr<Graphic> a_graphic;
        };

        // Graphic object with a texture
        class Graphic_Texture_Object : public Graphic_Base_Object{
            // Class representating a graphic object with a texture
        public:
            // All possible displaying type
            enum Texture_Displaying {TD_Fill,TD_From_Height,TD_From_Width,TD_Pixel_Size};

            // Graphic_Base_Object constructor
            Graphic_Texture_Object(std::weak_ptr<Graphic> graphic_base);
            virtual ~Graphic_Texture_Object() = default;

            // Draws the object on an image
            virtual void draw_on_image(std::shared_ptr<scls::__Image_Base>);

            // Loads the last texture of the object
            void load_last_texture();

            // Coordinates datas
            int graphic_x_to_texture_x(scls::Fraction x);
            int graphic_y_to_texture_y(scls::Fraction y);
            double texture_x_to_graphic_x(int x);
            double texture_y_to_graphic_y(int y);

            // Update the texture
            void update_texture(){a_last_texture.reset();};

            // Returns the source to a XML text
            virtual std::string to_displayed_text();
            virtual std::string to_xml_text();
            virtual std::string to_xml_text_base();
            virtual std::string to_xml_text_object_name();
            std::string to_xml_text_source();
            std::string to_xml_text_texture_displaying();

            // Getters and setters
            scls::__Image_Base* last_texture() const {return a_last_texture.get();};
            void set_source(std::string new_source) {a_source = new_source;}
            void set_texture(scls::Image new_texture){set_texture(new_texture.image_shared_ptr());};
            void set_texture(std::shared_ptr<scls::__Image_Base> new_texture){a_texture=new_texture;a_source=std::string();update_texture();};
            void set_texture(std::string path){if(path != std::string()){set_texture(std::make_shared<scls::__Image_Base>(path));}a_source=path;};
            void set_texture_displaying(std::string new_texture_displaying){if(new_texture_displaying == std::string("fill")){set_texture_displaying(Texture_Displaying::TD_Fill);}else if(new_texture_displaying == std::string("from_height")){set_texture_displaying(Texture_Displaying::TD_From_Height);}else if(new_texture_displaying == std::string("from_width")){set_texture_displaying(Texture_Displaying::TD_From_Width);}else if(new_texture_displaying == std::string("pixel_size")){set_texture_displaying(Texture_Displaying::TD_Pixel_Size);}}
            void set_texture_displaying(Texture_Displaying new_texture_displaying){a_texture_displaying = new_texture_displaying;}
            std::string source() const {return a_source;}
            scls::__Image_Base* texture() const {return a_texture.get();}
            Texture_Displaying texture_displaying() const {return a_texture_displaying;};
            std::shared_ptr<scls::__Image_Base> texture_shared_ptr() const {return a_texture;}

        private:
            //If the texture is drew on the image or not
            bool a_drew_on_image = true;
            // Source of the texture of the object
            std::string a_source = std::string();
            // Texture of the object
            std::shared_ptr<scls::__Image_Base> a_last_texture;
            int a_last_texture_height = -1;int a_last_texture_width = -1;
            std::shared_ptr<scls::__Image_Base> a_texture;
            // Way to display the texture
            Texture_Displaying a_texture_displaying = Texture_Displaying::TD_Fill;

        }; typedef Graphic_Texture_Object Graphic_Texture;
        class Graphic_Texture_Plane : public Graphic_Texture_Object{
            // Class representating a graphic object with a texture
        public:
            // Graphic_Texture_Plane constructor
            Graphic_Texture_Plane(std::weak_ptr<Graphic> graphic_base);
            // Graphic_Texture_Plane destructor
            ~Graphic_Texture_Plane(){};

            // Draws the object on an image
            //virtual void draw_on_image(std::shared_ptr<scls::__Image_Base>);

            // Returns the source to a XML text
            virtual std::string to_xml_text_object_name();

            // Getters and setters
            Plane_Base* plane() {return &a_plane;};
        private:
            // Plane
            Plane_Base a_plane;
        };
        class Graphic_Texture_Table : public Graphic_Texture_Object{
            // Class representating a graphic object with a table
        public:

            //******************
            // Graphic_Texture_Table actions
            //******************

            //******************
            // Base Graphic_Texture_Table members
            //******************

            // Graphic_Texture_Table constructor
            Graphic_Texture_Table(std::weak_ptr<Graphic> graphic_base):Graphic_Texture_Object(graphic_base){};
            // Graphic_Texture_Table destructor
            ~Graphic_Texture_Table(){};

            // Draws the object on an image
            virtual void draw_on_image(std::shared_ptr<scls::__Image_Base> image);

            // Returns a parameter by its name
            virtual std::string parameter(std::string parameter);
            // Sets a parameter by its name
            virtual void set_parameter(std::string parameter_name, std::string parameter_value, std::string parameter_value_start, double proportion);

            // Returns the source to a XML text
            virtual std::string to_xml_text();
            virtual std::string to_xml_text_object_name();
            std::string to_xml_text_font_size() const;
            std::string to_xml_text_loaded() const;

            // Getters and setters
            void set_table(std::shared_ptr<scls::Table_Base> new_table){a_table = new_table;};
            scls::Table_Base* table() const {return a_table.get();};

            // TEMP
            void set_xml(std::string new_xml){a_xml = new_xml;};

            //******************
            // Hierarchy functions
            //******************

            // Updates the actions of the object
            virtual bool update_action(double used_delta_time, scls::Action* action, int& deleted_objects);
        private:
            // Needed table
            std::shared_ptr<scls::Table_Base> a_table = scls::Table_Base::new_table();
            // XML code for this table (TEMP)
            std::string a_xml;
        };

        // Needed fragment shader for the function
        //static std::string graphic_function_fragment_shader(scls::__Formula needed_formula);

        // Datas set in a graphic
        class Datas_Set : public Graphic_Base_Object {
            // Class representating a set of numeric datas
        public:
            // Types of datas sets
            enum Datas_Set_Type {DST_Histogram, DST_Point_Cloud, DST_Point_Cloud_Linked};
            enum Datas_Set_Display_Type {DSDT_Average, DSDT_Value};

            // Datas_Set constructor
            Datas_Set(std::weak_ptr<Graphic> graphic_base, std::string name):Graphic_Base_Object(graphic_base){};
            virtual ~Datas_Set() = default;

            // Adds a data to the datas set
            void add_data(scls::Fraction new_data){a_datas.push_back(new_data);};

            // Returns the datas set to an image
            std::shared_ptr<scls::__Image_Base> to_image();
            std::shared_ptr<scls::__Image_Base> to_image_histogram();
            std::shared_ptr<scls::__Image_Base> to_image_point_cloud();

            // Getters and setters
            std::vector<scls::Fraction>& datas(){return a_datas;};
            Datas_Set_Display_Type display_type() const {return a_display_type;};
            scls::Fraction fixed_max() const {return a_fixed_max;};
            scls::Fraction fixed_min() const {return a_fixed_min;};
            void set_display_type(Datas_Set_Display_Type new_display_type){a_display_type = new_display_type;};
            void set_fixed_max(scls::Fraction new_fixed_max) {a_fixed_max = new_fixed_max;a_fixed_max_used = true;};
            void set_fixed_min(scls::Fraction new_fixed_min) {a_fixed_min = new_fixed_min;a_fixed_min_used = true;};
            void set_type(Datas_Set_Type new_type){a_type = new_type;};
            Datas_Set_Type type() const {return a_type;};
        private:
            // Datas in the datas set
            std::vector<scls::Fraction> a_datas;
            // Display type of data set
            Datas_Set_Display_Type a_display_type = Datas_Set_Display_Type::DSDT_Value;
            // Fixed values in the set
            scls::Fraction a_fixed_max = -1;bool a_fixed_max_used = false;
            scls::Fraction a_fixed_min = -1;bool a_fixed_min_used = true;
            // Type of data set
            Datas_Set_Type a_type = Datas_Set_Type::DST_Histogram;
        };

        // Function in a graphic
        class Graphic_Function : public Graphic_Base_Object {
            // Class representating a function for a graphic
        public:

            // Graphic_Function constructor
            Graphic_Function(std::weak_ptr<Graphic> graphic_base, std::shared_ptr<Function_Studied> function_studied);
            virtual ~Graphic_Function() = default;

            // Add a curve area
            void add_curve_area(scls::Fraction start, scls::Fraction end, int rectangle_number){Curve_Area to_add;to_add.area_start = start;to_add.area_end=end;to_add.rectangle_number=rectangle_number;a_curve_areas.push_back(to_add);};

            // Add a fill area
            void add_fill_area(scls::Fraction start, scls::Fraction end){Fill_Area to_add;to_add.area_start = start;to_add.area_end=end;a_fill_areas.push_back(to_add);};

            // Draws the object on an image
            virtual void draw_on_image(std::shared_ptr<scls::__Image_Base>);

            // Returns a parameter by its name
            virtual std::string parameter(std::string parameter_name);
            // Sets a parameter by its name
            virtual void set_parameter(std::string parameter_name, std::string parameter_value, std::string parameter_value_start, double proportion, std::vector<std::shared_ptr<scls::Object>>* buffer);

            // Getters and setters
            scls::Color color() const {return a_function_studied.get()->color();};
            scls::Fraction curve_area_end(int n){return a_curve_areas.at(n).area_end;};
            int curve_areas_number(){return a_curve_areas.size();};
            scls::Fraction curve_area_start(int n){return a_curve_areas.at(n).area_start;};
            int curve_area_rectangle_number(int n){return a_curve_areas.at(n).rectangle_number;};
            scls::Set_Number* definition_set(){return a_function_studied.get()->definition_set();};
            scls::Fraction end(){return a_function_studied.get()->end();};
            scls::Fraction fill_area_end(int n){return a_fill_areas.at(n).area_end;};
            int fill_areas_number(){return a_fill_areas.size();};
            scls::Fraction fill_area_start(int n){return a_fill_areas.at(n).area_start;};
            scls::Formula_Base_Template<scls::Double>& formula(){return *a_function_studied.get()->formula();};
            Function_Studied* function()const{return a_function_studied.get();};
            int line_width() const {return a_function_studied.get()->line_width();};
            double middle_x() const {return a_graphic_base.get()->x_middle_in_canonical_base();};
            double middle_y() const {return a_graphic_base.get()->y_middle_in_canonical_base();};
            std::string name() const {return a_function_studied.get()->name();};
            double pixel_by_case_x() const {return a_graphic_base.get()->a_pixel_by_case_x;};
            double pixel_by_case_y() const {return a_graphic_base.get()->a_pixel_by_case_y;};
            void set_end(scls::Fraction f){a_function_studied.get()->set_end(f);};
            void set_graphic_base(std::shared_ptr<Graphic_Base> base) {a_graphic_base=base;};
            void set_line_width(int new_line_width){a_function_studied.get()->set_line_width(new_line_width);};

        private:
            // Needed curves area
            struct Curve_Area{scls::Fraction area_end = 1;scls::Fraction area_start = 0;int rectangle_number = 10;};
            std::vector<Curve_Area> a_curve_areas;

            // Needed fill area
            struct Fill_Area{scls::Fraction area_end = 1;scls::Fraction area_start = 0;};
            std::vector<Fill_Area> a_fill_areas;

            // Formula of the function
            std::shared_ptr<Function_Studied> a_function_studied;
            // Datas about the plane
            std::shared_ptr<Graphic_Base> a_graphic_base;
        };

        // Field in a graphic
		class Graphic_Field : public Graphic_Base_Object {
			// Class representing a function for a graphic
		public:

			// Graphic_Field constructor
        	Graphic_Field(std::weak_ptr<Graphic> graphic_base);
			virtual ~Graphic_Field() = default;

			// Draws the object on an image
			virtual void draw_on_image(std::shared_ptr<scls::__Image_Base>);

			// Function called to update the circle
            virtual int update(double used_delta_time);

			// Getters and setters
			double middle_x() const {return a_graphic_base.get()->x_middle_in_canonical_base();};
			double middle_y() const {return a_graphic_base.get()->y_middle_in_canonical_base();};
			double pixel_by_case_x() const {return a_graphic_base.get()->a_pixel_by_case_x;};
			double pixel_by_case_y() const {return a_graphic_base.get()->a_pixel_by_case_y;};
			void set_formula_x(std::shared_ptr<scls::Formula_Base_Template<scls::Double>> new_formula_x){a_formula_x = new_formula_x;}
			void set_formula_y(std::shared_ptr<scls::Formula_Base_Template<scls::Double>> new_formula_y){a_formula_y = new_formula_y;}
			void set_graphic_base(std::shared_ptr<Graphic_Base> base) {a_graphic_base=base;};

		private:

			// Formula for the X and Y
			std::shared_ptr<scls::Formula_Base_Template<scls::Double>> a_formula_x;
			std::shared_ptr<scls::Formula_Base_Template<scls::Double>> a_formula_y;

		    // Datas about the arrows
		    scls::Color a_arrows_color = scls::Color(0, 0, 0);
		    int a_arrows_width = 6;

			// Points for the arrows
			std::vector<scls::Point_2D> a_arrows_starts;

			// Datas about the plane
			std::shared_ptr<Graphic_Base> a_graphic_base;
		};
        class Graphic_Scalar_Field : public Graphic_Base_Object {
            // Class representing a function for a scalar graphic
        public:

            // Graphic_Scalar_Field constructor
            Graphic_Scalar_Field(std::weak_ptr<Graphic> graphic_base);
            virtual ~Graphic_Scalar_Field() = default;

            // Draws the object on an image
            virtual void draw_on_image(std::shared_ptr<scls::__Image_Base>);

            // Function called to update the circle
            virtual int update(double used_delta_time);

            // Getters and setters
            double middle_x() const {return a_graphic_base.get()->x_middle_in_canonical_base();};
            double middle_y() const {return a_graphic_base.get()->y_middle_in_canonical_base();};
            double pixel_by_case_x() const {return a_graphic_base.get()->a_pixel_by_case_x;};
            double pixel_by_case_y() const {return a_graphic_base.get()->a_pixel_by_case_y;};
            void set_formula(const std::shared_ptr<scls::Formula_Base_Template<scls::Double>>& new_formula){a_formula = new_formula;}
            void set_graphic_base(const std::shared_ptr<Graphic_Base>& base) {a_graphic_base=base;};

        private:

            // Formula for the field
            std::shared_ptr<scls::Formula_Base_Template<scls::Double>> a_formula;

            // Datas about the plane
            std::shared_ptr<Graphic_Base> a_graphic_base;
        };

        // Text in a graphic
        class Graphic_Text : public Graphic_Base_Object{
        public:
            // Graphic_Text constructor
            Graphic_Text(std::weak_ptr<Graphic> graphic_base);
            virtual ~Graphic_Text() = default;

            // Moves an object to a position, from an another position
            void move_from_to(scls::Point_2D pos_1, scls::Point_2D pos_2, double proportion){scls::Point_2D new_pos = pos_1 + (pos_2 - pos_1) * proportion;set_x(new_pos.x());set_y(new_pos.y());};

            // Draws the object on an image
            void draw_on_image(std::shared_ptr<scls::__Image_Base> image);

            // Returns the final content in the object
            void final_content(std::shared_ptr<scls::XML_Text_Base>& one_balise);
            std::shared_ptr<scls::XML_Text_Base> final_content();

            // Returns the name of the object
            virtual std::string to_displayed_text();
            virtual std::string to_xml_text();
            std::string to_xml_text_alignment_horizontal();
            std::string to_xml_text_background_color();
            std::string to_xml_text_color() const;
            std::string to_xml_text_font_size();
            std::string to_xml_text_font_size_in_scale();
            std::string to_xml_text_object_name();

            // Getters and setters
            scls::Alignment_Horizontal alignment_horizontal() const {return style().alignment_horizontal();};
            scls::Color background_color() const {return style().background_color();};
            scls::Color color() const {return style().color();};
            std::string content() const {return a_content;};
            scls::Fraction font_size_in_scale() const {return a_font_size_in_scale;};
            void set_color(scls::Color new_color){a_style.set_color(new_color);};
            void set_content(std::string needed_content){a_content = needed_content;};
            void set_font_size_in_scale(scls::Fraction new_font_size_in_scale){a_font_size_in_scale = new_font_size_in_scale;};
            void set_style(scls::Text_Style needed_style){a_style = needed_style;};
            void set_text_image_generator(std::shared_ptr<scls::Text_Image_Generator> new_text_image_generator){a_text_image_generator = new_text_image_generator;};
            scls::Text_Style style() const {return a_style;};
        private:
            // Content of the text
            std::string a_content;
            // Style of the text
            scls::Fraction a_font_size_in_scale = -1;
            scls::Text_Style a_style;
            // Text image generator
            std::shared_ptr<scls::Text_Image_Generator> a_text_image_generator;
        };

        //******************
        //
        // Graphic main members
        //
        //******************

        //******************
        // Action handling
        //******************

        // Returns an action function by its name
        __Graphic_Object_Base::Action_Function* action_function_by_name(std::string needed_name);
        std::shared_ptr<__Graphic_Object_Base::Action_Function> action_function_by_name_shared_ptr(std::string needed_name);

        // Adds a wait action
        std::shared_ptr<__Graphic_Object_Base::Action_Wait> add_action_wait(double time);
        // Adds a move action
        std::shared_ptr<__Graphic_Object_Base::Action_Move> add_action_move(double x_end, double y_end, double needed_speed);

        // Clears the actions of the graphic
        void clear_actions();

        // Adds a signal
        void add_signal(std::string new_signal);

        // Returns if the graphic contains a signal
        bool contains_signal(std::string signal_to_test);

        //******************
        // Graphic handling
        //******************

        // Destructor
        virtual ~Graphic() = default;

        // Returns a new graphic
        static std::shared_ptr<Graphic> new_graphic(scls::_Window_Advanced_Struct* window_struct);
        static std::shared_ptr<Graphic> new_graphic();

        // Creates the background texture
        void create_background_texture(std::shared_ptr<scls::__Image_Base> image);
        void create_background_texture(int image_width, int image_height);
        void create_background_texture(std::string path);

        // Returns a parameter by its name
        virtual std::string parameter(std::string parameter);

        // Sets the size of the image
        void set_image_size(int image_width, int image_height);
        // Sets the middle of the base
        void set_middle(double middle_x, double middle_y);
        // Sets the scale of the base
        void set_height_with_same_ratio(double height);
        void set_scale(double width, double height, bool width_used, bool height_used);
        void set_scale(double width, double height);

        // Soft reset the graphic
        virtual void soft_reset();
        // Updates the object
        bool update_object_action(__Graphic_Object_Base* object, double used_delta_time);
        void update_delete();
        virtual bool update_graphic_action(double used_delta_time);
        virtual bool update_object_action(__Graphic_Object_Base* object, scls::Action_Structure* structure, double used_delta_time);
        virtual void update(double used_delta_time);

        // Annoying functions to draw the image
        int graphic_x_to_pixel_x(scls::Fraction x, int needed_width);
        int graphic_x_to_pixel_x(scls::Fraction x, std::shared_ptr<scls::__Image_Base>& needed_image){return graphic_x_to_pixel_x(x, needed_image.get()->width());};
        int graphic_y_to_pixel_y(scls::Fraction y, int needed_height);
        int graphic_y_to_pixel_y(scls::Fraction y, std::shared_ptr<scls::__Image_Base>& needed_image){return graphic_y_to_pixel_y(y, needed_image.get()->height());};
        int graphic_y_to_pixel_y_inversed(double y, int needed_height);
        int graphic_y_to_pixel_y_inversed(scls::Fraction y, int needed_height);
        int graphic_y_to_pixel_y_inversed(double y, std::shared_ptr<scls::__Image_Base>& needed_image){return graphic_y_to_pixel_y_inversed(y, needed_image.get()->height());};
        int graphic_y_to_pixel_y_inversed(scls::Fraction y, std::shared_ptr<scls::__Image_Base>& needed_image){return graphic_y_to_pixel_y_inversed(y, needed_image.get()->height());};
        scls::Fraction pixel_x_to_graphic_x(int x, int needed_width);
        scls::Fraction pixel_x_to_graphic_x(int x, std::shared_ptr<scls::__Image_Base> needed_image);
        scls::Fraction pixel_y_to_graphic_y(int y, int needed_height);
        scls::Fraction pixel_y_to_graphic_y(int y, std::shared_ptr<scls::__Image_Base> needed_image);
        // Draw the bases of the image
        void image_draw_base(std::shared_ptr<scls::__Image_Base> to_return);

        // Sets an object at the background object
        void set_background_object(__Graphic_Object_Base* object);
        // Sets an object at the foreground object
        void set_foreground_object(std::vector<std::shared_ptr<__Graphic_Object_Base>> objects);
        void set_foreground_object(std::shared_ptr<__Graphic_Object_Base> object);
        void set_foreground_object(__Graphic_Object_Base* object);
        // Sets an object render before an other
        void set_object_render_before(std::shared_ptr<__Graphic_Object_Base> object, __Graphic_Object_Base* object_to_render_before);

        // Adds a field / function to the graphic
        std::shared_ptr<Graphic_Field> add_field();
        std::shared_ptr<Graphic_Scalar_Field> add_scalar_field();
        std::shared_ptr<Graphic_Function> add_function(std::shared_ptr<Function_Studied> function_studied);
        // Resets the object
        virtual void reset();
        // Returns the image of the graphic
        virtual std::shared_ptr<scls::__Image_Base> to_image(int width_in_pixel, int height_in_pixel);

        //******************
        // Circles
        //******************

        // Adds a circle to the graphic
        void add_circle(std::shared_ptr<Circle> circle_to_add);
        // Returns a circle by its id / name
        Circle* circle_by_id(int circle_id);
        std::shared_ptr<Circle> circle_by_id_shared_ptr(int circle_id);
        Circle* circle_by_name(std::string name);
        std::shared_ptr<Circle> circle_by_name_shared_ptr(std::string name);
        // Creates a new circle in the graphic
        template <typename T> std::shared_ptr<T> new_circle(std::string circle_name, std::weak_ptr<__Graphic_Object_Base> parent, double x, double y, double radius_x, double radius_y){std::shared_ptr<T>created_circle=std::make_shared<T>(graphic_base_shared_ptr(), circle_name, x, y, radius_x, radius_y);created_circle.get()->set_this_object(created_circle);created_circle.get()->set_parent(parent);add_circle(created_circle);return created_circle;};
        template <typename T> std::shared_ptr<T> new_circle(std::string circle_name, __Graphic_Object_Base* parent, double x, double y, double radius_x, double radius_y){if(parent==0){return new_circle<T>(circle_name, std::weak_ptr<__Graphic_Object_Base>(), x, y, radius_x, radius_y);}return new_circle<T>(circle_name, parent->this_object_shared_ptr(), x, y, radius_x, radius_y);};
        template <typename T> std::shared_ptr<T> new_circle(std::string circle_name, std::weak_ptr<__Graphic_Object_Base> parent, scls::Point_2D center, double radius){return new_circle<T>(circle_name, parent, center.x(), center.y(), radius, radius);};
        template <typename T> std::shared_ptr<T> new_circle(std::string circle_name, double x, double y, double radius){return new_circle<T>(circle_name, std::weak_ptr<__Graphic_Object_Base>(), x, y, radius, radius);};
        template <typename T> std::shared_ptr<T> new_circle(std::string circle_name, scls::Point_2D_Formula center, double radius_x, double radius_y){return new_circle<T>(circle_name, std::weak_ptr<__Graphic_Object_Base>(), center.x()->value_to_double(), center.y()->value_to_double(), radius_x, radius_y);};
        template <typename T> std::shared_ptr<T> new_circle(std::string circle_name, scls::Point_2D_Formula center, double radius){return new_circle<T>(circle_name, std::weak_ptr<__Graphic_Object_Base>(), center.x()->value_to_double(), center.y()->value_to_double(), radius, radius);};
        template <typename T> std::shared_ptr<T> new_circle(std::string circle_name, std::weak_ptr<__Graphic_Object_Base> parent){return new_circle<T>(circle_name, parent, 0, 0, 1, 1);};
        template <typename T> std::shared_ptr<T> new_circle(std::string circle_name){return new_circle<T>(circle_name, std::weak_ptr<__Graphic_Object_Base>(), 0, 0, 1, 1);};
        // Removes circle from the graphic
        std::shared_ptr<Circle> remove_circle(std::string circle_name);

        //******************
        // Datas set
        //******************

        // Handle datas set
        // Adds a datas set to the graphic
        void add_datas_set(std::shared_ptr<Datas_Set> needed_datas_set){a_datas_sets.push_back(needed_datas_set);};
        // Draws a datas set on the graphic
        void draw_datas_set(Datas_Set* needed_datas_set, std::shared_ptr<scls::__Image_Base> to_return);
        // Creates and returns a datas set
        std::shared_ptr<Datas_Set> new_datas_set(std::string name){std::shared_ptr<Datas_Set>to_return=std::make_shared<Datas_Set>(a_this_object, name);add_datas_set(to_return);return to_return;};

        //******************
        // Forms
        //******************

        // Adds a form to the graphic
        void add_form(std::shared_ptr<Form_2D> needed_formd_2d);
        // Returns a form by its name / id
        Form_2D* form_2d_by_id(int form_id);
        std::shared_ptr<Form_2D> form_2d_by_id_shared_ptr(int form_id);
        Form_2D* form_2d_by_name(std::string form_name);
        std::shared_ptr<Form_2D> form_2d_by_name_shared_ptr(std::string form_name);
        Form_2D* form(std::string form_name);
        std::shared_ptr<Form_2D> form_shared_ptr(std::string form_name);
        // Creates and returns a form from a face
        std::shared_ptr<Form_2D> new_form_from_face(std::string name, scls::model_maker::Face* face);
        // Sets the points in a form of the graphic
        void set_form_points(Form_2D* needed_form, std::string points);
        void set_form_points(std::shared_ptr<Form_2D> needed_form, std::string points);
        // Sets the polygon in a form of the graphic
        void set_form_polygon(Form_2D* needed_form, int polygon);

        // Creates and returns a form (and its point)
        void __new_form_xml(Form_2D* needed_form_2d, std::shared_ptr<scls::XML_Text_Base> xml);
        std::shared_ptr<Form_2D> __new_form(std::string name, __Graphic_Object_Base* parent, double x_1, double y_1, double x_2, double y_2, double x_3, double y_3,double x_4, double y_4);
        std::shared_ptr<Form_2D> new_form(std::string name, __Graphic_Object_Base* parent, double x_1, double y_1, double x_2, double y_2, double x_3, double y_3,double x_4, double y_4);
        std::shared_ptr<Form_2D> new_form(std::string name, double x_1, double y_1, double x_2, double y_2, double x_3, double y_3, double x_4, double y_4);
        std::shared_ptr<Form_2D> new_form(std::string name, std::vector<std::shared_ptr<__Graphic_Object_Base>> points);
        std::shared_ptr<Form_2D> new_form(std::string name, __Graphic_Object_Base* parent);
        std::shared_ptr<Form_2D> new_form(std::string name, std::string points);
        template <typename T = Form_2D> std::shared_ptr<T> __new_form(std::string name, std::weak_ptr<__Graphic_Object_Base> parent){std::shared_ptr<T>to_return;to_return.reset(new T(graphic_base_shared_ptr(), name));to_return.get()->set_this_object(to_return);to_return.get()->set_parent(parent);to_return.get()->set_unknowns(unknowns_shared_ptr());return to_return;};
        template <typename T = Form_2D> std::shared_ptr<T> new_form(std::string name, std::weak_ptr<__Graphic_Object_Base> parent){std::shared_ptr<T>to_return = __new_form<T>(name, parent);add_form(to_return);return to_return;};
        template <typename T = Form_2D> std::shared_ptr<T> new_form(std::string name){return new_form(name, std::weak_ptr<__Graphic_Object_Base>());};
        template <typename T = Form_2D> std::shared_ptr<T> new_form(std::shared_ptr<scls::XML_Text_Base> xml){std::shared_ptr<T> created_form = new_form<T>(std::string(), std::weak_ptr<__Graphic_Object_Base>());__new_form_xml(created_form.get(), xml);return created_form;};
        // Creates and returns a form as a polygon
        std::shared_ptr<Form_2D> new_form_polygon(std::string name, int point_number);
        // Creates and returns a rect / square (and its point)
        std::shared_ptr<Form_2D> __new_rect(std::string name, __Graphic_Object_Base* parent, double x, double y, double width, double height);
        std::shared_ptr<Form_2D> new_rect(std::string name, __Graphic_Object_Base* parent, double x, double y, double width, double height);
        std::shared_ptr<Form_2D> new_rect(std::string name, double x, double y, double width, double height);
        // Creates and returns a triangle (and its point)
        std::shared_ptr<Form_2D> new_triangle(std::string name, scls::Fraction x_1, scls::Fraction y_1, scls::Fraction x_2, scls::Fraction y_2, scls::Fraction x_3, scls::Fraction y_3);

        // Handle lines
        // Creates and returns a line (and its points)
        template <typename T = Form_2D> std::shared_ptr<T> new_line(std::string name, __Graphic_Object_Base* parent, double x_1, double y_1, double x_2, double y_2) {
            if(name == std::string()){name = std::string("line_");}
            std::shared_ptr<T>to_return;
            if(parent == 0){to_return = new_form<T>(name, std::shared_ptr<__Graphic_Object_Base>());}
            else{to_return = new_form<T>(name, parent->this_object_shared_ptr());}
            double needed_distance = std::sqrt(std::pow(x_2 - x_1, 2) + std::pow(y_2 - y_1, 2));
            double needed_height = 1;
            double needed_width = needed_distance;
            double needed_x = (x_2 + x_1) / 2.0;
            double needed_y = (y_2 + y_1) / 2.0;
            to_return.get()->set_height(needed_height);to_return.get()->set_width(needed_width);
            to_return.get()->set_x(needed_x);to_return.get()->set_y(needed_y);
            to_return.get()->set_rotation(-scls::vector_2d_angle(x_2 - x_1, y_2 - y_1) * SCLS_RADIANS_TO_ANGLE);

            // Add the points
            to_return.get()->new_point(-0.5, 0);
            to_return.get()->new_point(0.5, 0);
            add_form(to_return);__line_number++;
            return to_return;

            // Add the points
            x_1 -= needed_x;x_2 -= needed_x;x_1 /= needed_width;x_2 /= needed_width;
            y_1 -= needed_y;y_2 -= needed_y;y_1 /= needed_height;y_2 /= needed_height;
            to_return.get()->new_point(x_1, y_1);
            to_return.get()->new_point(x_2, y_2);
            add_form(to_return);__line_number++;
            return to_return;
        }
        template <typename T = Form_2D> std::shared_ptr<T> new_line(std::string name, double x_1, double y_1, double x_2, double y_2){return new_line<T>(name, 0, x_1, y_1, x_2, y_2);};
        template <typename T = Form_2D> std::shared_ptr<T> new_line(std::string name, std::shared_ptr<__Graphic_Object_Base> point_1, std::shared_ptr<__Graphic_Object_Base> point_2) {
            // Create the form
            std::shared_ptr<T>to_return=new_form<T>(name, std::weak_ptr<__Graphic_Object_Base>());

            // Put each points
            to_return.get()->add_point_external(point_1);
            to_return.get()->add_point_external(point_2);

            // Return the result
            return to_return;
        }
        std::shared_ptr<Form_2D> new_line(std::string name, std::shared_ptr<__Graphic_Object_Base> point_1, scls::Point_2D point_2);
        std::shared_ptr<Form_2D> new_line(std::string name, std::shared_ptr<__Graphic_Object_Base> point_1, std::shared_ptr<__Graphic_Object_Base> point_2);

        //******************
        // Other objects
        //******************

        // Creates an another object
        template <typename T = Graphic_Base_Object> std::shared_ptr<T> new_object(std::string name){std::shared_ptr<T> created_object = std::make_shared<T>(a_this_object);created_object.get()->set_name(name);created_object.get()->set_this_object(created_object);a_objects.push_back(created_object);return created_object;};
        template <typename T = Graphic_Base_Object> std::shared_ptr<T> new_object(std::string name, __Graphic_Object_Base* parent){std::shared_ptr<T> created_object = new_object<T>(name);created_object.get()->set_parent(parent);return created_object;};
        template <typename T = Graphic_Base_Object> std::shared_ptr<T> new_object(std::string name, double x, double y){std::shared_ptr<T> created_object = new_object<T>(name);created_object.get()->set_x(x);created_object.get()->set_y(y);return created_object;};
        template <typename T = Graphic_Base_Object> std::shared_ptr<T> new_object(std::string name, __Graphic_Object_Base* parent, double x, double y){std::shared_ptr<T> created_object = new_object<T>(name, x, y);created_object.get()->set_parent(parent);return created_object;};

        //******************
        // Points
        //******************

        // Adds a points to the graphic
        void add_point(std::shared_ptr<Point_2D> needed_point);
        // Returns a point by his name
        std::shared_ptr<Point_2D> point_shared_ptr(std::string point_name);
        Point_2D* point(std::string point_name);
        // Creates and returns a new point in the graphic
        template <typename T> std::shared_ptr<T> new_point(std::string name, scls::Fraction x, scls::Fraction y){std::shared_ptr<T>needed=std::make_shared<T>(graphic_base_shared_ptr(), name, x, y);needed.get()->set_type(Vector_Type::VT_Point);add_point(needed);return needed;};
        std::shared_ptr<Point_2D> new_point(std::string name, __Graphic_Object_Base* parent, double x, double y);
        std::shared_ptr<Point_2D> new_point(std::string name, double x, double y);
        std::shared_ptr<Point_2D> new_point(std::string name, scls::model_maker::Point* needed_point);
        std::shared_ptr<Point_2D> new_point(std::string name, scls::Point_2D needed_point);

        //******************
        // Text
        //******************

        // Adds an text to the graphic
        void add_text(std::shared_ptr<Graphic_Text> text);
        // Creates and returns a new text in the graphic
        std::shared_ptr<Graphic_Text> new_text(std::string name, std::string content, scls::Fraction x, scls::Fraction y, scls::Text_Style style);
        std::shared_ptr<Graphic_Text> new_text(std::string name, std::string content, Point_2D position, scls::Text_Style style);
        // Returns a text by his name
        std::shared_ptr<Graphic_Text> text_by_name_shared_ptr(std::string text_name);

        //******************
        // Texture
        //******************

        // Adds a texture to the graphic
        void add_texture_object(std::shared_ptr<Graphic_Texture> current_texture);
        // Creates and returns a new texture object
        template <typename T> std::shared_ptr<T> new_texture_object(std::string object_name, __Graphic_Object_Base* parent){std::shared_ptr<T> current_texture=std::make_shared<T>(a_this_object);current_texture.get()->set_namespace(environment()->create_namespace("object"));current_texture.get()->set_this_object(current_texture);current_texture.get()->set_unknowns(unknowns_shared_ptr());add_texture_object(current_texture);current_texture.get()->set_name(object_name);current_texture->set_parent(parent);current_texture.get()->after_creation();return current_texture;};
        template <typename T> std::shared_ptr<T> new_texture_object(double x, double y){std::shared_ptr<T> current_texture=std::make_shared<T>(a_this_object);current_texture.get()->set_namespace(environment()->create_namespace("object"));current_texture.get()->set_this_object(current_texture);current_texture.get()->set_unknowns(unknowns_shared_ptr());add_texture_object(current_texture);current_texture.get()->set_x(x);current_texture->set_y(y);current_texture.get()->after_creation();return current_texture;};
        template <typename T> std::shared_ptr<T> new_texture_object(std::string path, double x, double y){std::shared_ptr<T> current_texture=new_texture_object<T>(x, y);current_texture.get()->set_texture(path);return current_texture;};
        // Returns a texture object by its name
        std::shared_ptr<Graphic_Texture> texture_object_by_name(std::string needed_name);

        // Handle vectors
        // Adds a vector to the graphic
        std::shared_ptr<Point_2D> add_vector(Point_2D needed_vector){std::shared_ptr<Point_2D>new_vector=std::make_shared<Point_2D>(needed_vector);a_vectors.push_back(new_vector);return new_vector;};
        // Draws a vector on the graphic
        void draw_vector(Point_2D* needed_point, std::shared_ptr<scls::__Image_Base> to_return);

        //******************
        // Objects
        //******************

        // Handle all the objects
        // Returns the last created object
        __Graphic_Object_Base* last_object() const;
        // Returns an object shared ptr
        __Graphic_Object_Base* object_by_id(int id);
        std::shared_ptr<__Graphic_Object_Base> object_by_id_shared_ptr(int id);
        __Graphic_Object_Base* object_by_name(std::string name);
        std::shared_ptr<__Graphic_Object_Base> object_by_name_shared_ptr(std::string name);
        __Graphic_Object_Base* object_by_string(std::string name);
        std::shared_ptr<__Graphic_Object_Base> object_by_string_shared_ptr(std::string name);
        // Returns a list of objects shared ptr
        std::vector<std::shared_ptr<__Graphic_Object_Base>> objects_by_tag(std::string tag_name);
        // Returns a list of objects shared ptr by their type (to_xml_text_object_name())
        std::vector<std::shared_ptr<__Graphic_Object_Base>> objects_by_xml_type(std::string type_name);

        // Returns the middle position of the graphic
        scls::Fraction left_x() const;
        scls::Point_2D middle() const;
        double middle_x() const;
        void middle_x_add(double value);
        double middle_y() const;
        void middle_y_add(double value);
        void set_middle(scls::Point_2D new_middle);
        // Returns the number of pixel by case
        double pixel_by_case_x() const;
        double pixel_in_case_x(int case_number) const;
        double pixel_by_case_y() const;
        void set_pixel_by_case_x(double new_value);
        // Update the base
        void update_base();

        // Getters and setters
        void add_time(scls::Fraction new_time) {graphic_base()->a_time += new_time;};
        scls::Color background_color()const{return a_style.background_color();};
        scls::__Image_Base* background_texture() const {return a_background_texture.get();};
        std::shared_ptr<scls::__Image_Base> background_texture_shared_ptr() const {return a_background_texture;};
        scls::_Balise_Style_Container* balises() {return a_balises.get();};
        std::shared_ptr<scls::_Balise_Style_Container> balises_shared_ptr() {return a_balises;};
        std::vector<std::shared_ptr<Circle>>& circles(){return a_circles;};
        bool draw_background_texture() const {return a_draw_background_texture;};
        bool draw_base() const {return a_draw_base;};
        bool draw_sub_bases() const {return a_draw_sub_bases;};
        bool eco_mode() const {return a_graphic_base.get()->a_eco_mode;};
        pleos::Text_Environment* environment() const {return graphic_base()->a_environment.get();};
        std::shared_ptr<pleos::Text_Environment> environment_shared_ptr() const {return graphic_base()->a_environment;};
        std::vector<std::shared_ptr<Form_2D>>& forms_2d(){return a_forms_2d;};
        Graphic_Base* graphic_base() const {return a_graphic_base.get();};
        std::shared_ptr<Graphic_Base> graphic_base_shared_ptr() const {return a_graphic_base;};
        double height() const {return a_graphic_base.get()->a_height;};
        bool height_used() const {return a_graphic_base.get()->a_height_used;};
        std::vector<std::shared_ptr<__Graphic_Object_Base>>& objects(){return a_objects;};
        void pixel_by_case_x_add(double value) {set_pixel_by_case_x(a_graphic_base.get()->a_pixel_by_case_x + value);};
        void pixel_by_case_y_add(double value) {a_graphic_base.get()->a_pixel_by_case_y += value;};
        std::vector<std::shared_ptr<Point_2D>>& points(){return a_points;};
        void set_background_color(scls::Color new_background_color){a_style.set_background_color(new_background_color);};
        void set_draw_base(bool new_draw_base) {a_draw_base = new_draw_base;};
        void set_draw_sub_bases(bool new_draw_sub_bases) {a_draw_sub_bases = new_draw_sub_bases;};
        void set_eco_mode(bool new_eco_mode){a_graphic_base.get()->a_eco_mode = new_eco_mode;};
        void set_environment(std::shared_ptr<pleos::Text_Environment> new_environment){graphic_base()->a_environment = new_environment;}
        void set_style(scls::Text_Style new_style) {a_style = new_style;};
        void set_time(scls::Fraction new_time) {graphic_base()->a_time = new_time;};
        void set_title(std::string new_title){a_title = new_title;};
        void set_y_offset(int new_y_offset){a_graphic_base.get()->a_y_offset = new_y_offset;};
        scls::Text_Style style() const {return a_style;};
        std::vector<std::shared_ptr<Graphic_Text>>& texts(){return a_texts;};
        std::vector<std::shared_ptr<Graphic_Texture>>& textures(){return a_textures;};
        scls::Fraction time() const {return graphic_base()->a_time;};
        std::string title() const {return a_title;};
        scls::Formula_Base_Template<scls::Double>::Unknowns_Container* unknowns() const {return environment()->unknowns();};
        std::shared_ptr<scls::Formula_Base_Template<scls::Double>::Unknowns_Container> unknowns_shared_ptr() const {return environment()->unknowns_shared_ptr();};
        std::vector<std::shared_ptr<Point_2D>>& vectors(){return a_vectors;};
        double width() const {return a_graphic_base.get()->a_width;};
        bool width_used() const {return a_graphic_base.get()->a_width_used;};
        scls::_Window_Advanced_Struct* window_struct() const {return a_window_struct;};

        //******************
        //
        // Physic handling
        //
        //******************

        // Physic in a graphic object
        class Graphic_Physic : public scls::Physic_Object {
            // Class representating a physic handler in a graphic object
        public:

            // Graphic_Physic constructor
            Graphic_Physic(std::weak_ptr<__Graphic_Object_Base> attached_object, std::weak_ptr<scls::Transform_Object_2D> attached_transform):scls::Physic_Object(attached_transform){a_attached_object = attached_object;};
            Graphic_Physic(std::weak_ptr<__Graphic_Object_Base> attached_object):Graphic_Physic(attached_object, attached_object.lock().get()->attached_transform_shared_ptr()){};

            // Getters and setters
            __Graphic_Object_Base* attached_object()const{return a_attached_object.lock().get();};
            std::shared_ptr<__Graphic_Object_Base> attached_object_shared_ptr()const{return a_attached_object.lock();};
        private:
            // Attached object
            std::weak_ptr<__Graphic_Object_Base> a_attached_object;
        };

        // Adds a physic object
        void add_physic_object(std::shared_ptr<Graphic_Physic> new_object){a_physic_engine.add_physic_object(new_object);}
        // Deletes the physic in a case
        void delete_physic_object_case(Graphic::Graphic_Physic* to_delete);
        // Loads 100 X 100 physic map
        void load_physic_map(int middle_loading_x, int middle_loading_y){a_physic_engine.load_physic_map(middle_loading_x, middle_loading_y);};
        // Creates and return a new physic object
        std::shared_ptr<Graphic_Physic> new_physic_object(std::shared_ptr<__Graphic_Object_Base> object);
        // Returns a physic case by its coordinates
        scls::Physic_Case* physic_case(int x, int y);
        // Returns a converted physic object
        Graphic_Physic* physic_object(int position){return reinterpret_cast<Graphic_Physic*>(physic_objects().at(position).get());};
        // Returns a physic object by its attached object
        __Graphic_Object_Base* object_by_physic_object(scls::Physic_Object* attached_object);
        std::shared_ptr<__Graphic_Object_Base> object_by_physic_object_shared_ptr(scls::Physic_Object* attached_object);
        Graphic_Physic* physic_object_by_attached_object(__Graphic_Object_Base* attached_object);
        std::shared_ptr<scls::Physic_Object> physic_object_by_attached_object_shared_ptr(__Graphic_Object_Base* attached_object);
        // Returns a list of physic object in a rectr
        std::vector<Graphic_Physic*> physic_objects_in_rect(double x, double y, double width, double height);

        // Raycasts the map
        scls::Physic_Engine::Raycast_Result raycast(double x_start, double y_start, double x_direction, double y_direction, double distance);

        // Getters and setters
        scls::Physic_Engine* physic_engine() {return &a_physic_engine;};
        std::vector<std::vector<std::shared_ptr<scls::Physic_Case>>>& physic_map(){return a_physic_engine.physic_map();};
        std::vector<std::shared_ptr<scls::Physic_Object>>& physic_objects(){return a_physic_engine.physic_objects();};

        //******************
        //
        // Settings handling
        //
        //******************

        // Displays the objects in a scroller
        void display_objects_in_scroller(scls::GUI_Scroller_Choice* scroller);
        // Loads / saves the elements to handle a circle
        void load_circle_settings(scls::GUI_Object* object, pleos::Circle* needed_circle);
        void save_circle_settings(scls::GUI_Object* object, pleos::Circle* needed_circle);
        // Loads / saves the elements to handle a form
        void load_form_settings(scls::GUI_Object* object, pleos::Form_2D* needed_form);
        void save_form_settings(scls::GUI_Object* object, pleos::Form_2D* needed_form);

        // Returns the needed XML text to generate this graphic
        std::string to_xml_text();

        //******************
        //
        // Loading handling
        //
        //******************

        // Precise objects
        std::string graphic_from_xml_name(scls::XML_Attribute& attribute, std::shared_ptr<__Graphic_Object_Base> object, Text_Environment* environment);
        std::string graphic_from_xml_name(scls::XML_Attribute& attribute, std::string object_type, Text_Environment* environment);

        // Balises circle in the graphic
        bool graphic_from_xml_balise_attribute_circle(scls::XML_Attribute& attribute, std::shared_ptr<Circle> circle, Text_Environment* environment, scls::Text_Style text_style);
        // Balises form 2D in the graphic
        bool graphic_from_xml_balise_attribute_form_2d(scls::XML_Attribute& attribute, std::shared_ptr<Form_2D> object, Text_Environment* environment, scls::Text_Style text_style);
        // Balises object in the graphic
        bool graphic_from_xml_balise_attribute_object(scls::XML_Attribute& attribute, std::shared_ptr<__Graphic_Object_Base> object, Text_Environment* environment, scls::Text_Style text_style);
        // Balises physic in the graphic
        bool graphic_from_xml_balise_attribute_physic(scls::XML_Attribute& attribute, std::shared_ptr<__Graphic_Object_Base> object, std::shared_ptr<Graphic_Physic>& physic, Text_Environment* environment, scls::Text_Style text_style);
        // Balises object in the texture object
        bool graphic_from_xml_balise_attribute_texture_object(scls::XML_Attribute& attribute, std::shared_ptr<Graphic_Texture> object, Text_Environment* environment, scls::Text_Style text_style);

        // Balises in the graphic
        virtual std::shared_ptr<pleos::__Graphic_Object_Base> graphic_from_xml_balise(std::shared_ptr<scls::XML_Text_Base> xml, Text_Environment* environment, scls::Text_Style text_style);
        virtual std::shared_ptr<pleos::__Graphic_Object_Base> graphic_from_xml_balise_action(std::shared_ptr<scls::XML_Text_Base> xml, Text_Environment* environment, scls::Text_Style text_style, scls::Action_Structure* structure);
        virtual void __graphic_from_xml_balises(std::shared_ptr<scls::XML_Text_Base> xml, Text_Environment* environment, scls::Text_Style text_style, int graphic_width_in_pixel, int graphic_height_in_pixel);
        virtual void graphic_from_xml(std::shared_ptr<scls::XML_Text_Base> xml, scls::Text_Style needed_style, std::shared_ptr<Text_Environment> environment, int* graphic_width_in_pixel, int* graphic_height_in_pixel);
        void graphic_from_xml(std::shared_ptr<scls::XML_Text_Base> xml, scls::Text_Style needed_style, int* graphic_width_in_pixel, int* graphic_height_in_pixel);
        void graphic_from_xml(std::shared_ptr<scls::XML_Text_Base> xml, scls::Text_Style needed_style, std::shared_ptr<Text_Environment> environment);
        void graphic_from_xml(std::string to_parse, int graphic_width_in_pixel, int graphic_height_in_pixel);

        // Generates a new line from XML
        template <typename T = Form_2D> std::shared_ptr<T> new_line_xml(std::shared_ptr<scls::XML_Text_Base> xml, Text_Environment* environment){std::shared_ptr<pleos::__Graphic_Object_Base> o_1;std::shared_ptr<pleos::__Graphic_Object_Base> o_2;double x_1;double x_2;double y_1;double y_2;__new_line_xml(o_1, o_2, x_1, x_2, y_1, y_2, xml, environment);std::shared_ptr<T> created_line;if(o_1.get() == 0 || o_2.get() == 0){created_line = new_line<T>(std::string(), x_1, y_1, x_2, y_2);}else{created_line = new_line<T>(std::string(), o_1, o_2);}created_line.get()->set_namespace(environment->create_namespace("line"));return created_line;}
        void __new_line_xml(std::shared_ptr<pleos::__Graphic_Object_Base>& o_1, std::shared_ptr<pleos::__Graphic_Object_Base>& o_2, double& x_1, double& x_2, double& y_1, double& y_2, std::shared_ptr<scls::XML_Text_Base> xml, Text_Environment* environment);

        //******************
        //
        // Built-in features
        //
        //******************

        // Creates a number line
        void number_line(scls::Fraction x, scls::Fraction y, scls::Fraction length, scls::Fraction number_start, scls::Fraction number_end);

    protected:

        // Graphic constructor
        Graphic();

        // This object
        std::weak_ptr<Graphic> a_this_object;
        // Window struct
        scls::_Window_Advanced_Struct* a_window_struct = 0;

    private:

        //******************
        // Action handling
        //******************

        // Actions to do
        std::shared_ptr<__Graphic_Object_Base::Action_Thread> a_actions = std::make_shared<__Graphic_Object_Base::Action_Thread>();
        // Actions function
        std::vector<std::shared_ptr<__Graphic_Object_Base::Action_Function>> a_actions_functions = std::vector<std::shared_ptr<__Graphic_Object_Base::Action_Function>>();

        // Signal system
        std::list<std::string> a_signals = std::list<std::string>();

        //******************
        // Texture handling
        //******************

        // Background texture of the graphic
        std::shared_ptr<scls::__Image_Base> a_background_texture;
        // Things to draw
        char a_draw_background_texture = 1;
        bool a_draw_base = true;
        bool a_draw_sub_bases = true;
        // Style of the graphic
        scls::Text_Style a_style = scls::Text_Style();
        // Title of the graphic
        std::string a_title = std::string();

        // Background texture of the graphic
        std::shared_ptr<scls::_Balise_Style_Container> a_balises = std::make_shared<scls::_Balise_Style_Container>();
        // Loaded function
        std::vector<std::shared_ptr<Graphic_Function>> a_functions;
        // Datas about the plane
        std::shared_ptr<Graphic_Base> a_graphic_base = std::make_shared<Graphic_Base>();

        // Geometrical objects
        std::vector<std::shared_ptr<Circle>> a_circles;
        // Set of datas
        std::vector<std::shared_ptr<Datas_Set>> a_datas_sets;
        // Geometrical forms 2D
        std::vector<std::shared_ptr<Form_2D>> a_forms_2d;
        // All objects created
        std::vector<std::shared_ptr<__Graphic_Object_Base>> a_objects;
        // Geometrical point
        std::vector<std::shared_ptr<Point_2D>> a_points;
        // Text
        std::vector<std::shared_ptr<Graphic_Text>> a_texts;
        // Texture objects
        std::vector<std::shared_ptr<Graphic_Texture>> a_textures;
        // Geometrical vectors
        std::vector<std::shared_ptr<Point_2D>> a_vectors;

        //******************
        //
        // Physic handling
        //
        //******************

        // Physic engine
        scls::Physic_Engine a_physic_engine;

        //******************
        //
        // Transformation handling
        //
        //******************

        // Pixel to add to each case for graphic -> pixel size comparaison
        std::vector<long long int> a_pixel_case_repartition_x;
    };

    class Graphic_Object : public scls::GUI_Object {
        // Class representating an object containing a graphic
    public:

        class Graphic_GUI_Object : public Graphic::Graphic_Base_Object {
            // GUI object in a graphic
        public:
            // Graphic_GUI_Object constructor
            Graphic_GUI_Object(Graphic_Object* graphic_object, std::shared_ptr<scls::GUI_Object>needed_object):Graphic::Graphic_Base_Object(graphic_object->graphic_shared_ptr()),a_graphic_object(graphic_object),a_object(needed_object){needed_object.get()->set_ignore_click(true);needed_object.get()->set_texture_alignment(scls::T_Fill);};

            // Soft resets the object
            virtual void soft_reset(){Graphic::Graphic_Base_Object::soft_reset();object()->soft_reset();};
            virtual void soft_reset_physic(){if(a_physic_object.get()!=0){a_physic_object.get()->soft_reset();}};
            // Updates the object
            virtual int update(double used_delta_time){object()->update();return 1;};
            virtual void update_event(){object()->update_event();};

            // Move the GUI object
            void move_x(double new_velocity){physic_object()->set_velocity_x(new_velocity);};
            // Scale the GUI Object
            void scale(Graphic* graphic, int image_width, int image_height);

            // Sets the physic object
            void set_physic_object(bool is_static){a_physic_object=std::make_shared<Graphic::Graphic_Physic>(this_object_shared_ptr());a_physic_object.get()->set_this_object(a_physic_object);a_physic_object.get()->set_static(is_static);a_physic_object.get()->set_use_gravity(!is_static);graphic()->add_physic_object(a_physic_object);};

            // Getters and setters
            Graphic_Object* graphic_object() const {return a_graphic_object;};
            scls::GUI_Object* object() const {return a_object.get();};
            std::shared_ptr<scls::GUI_Object> object_shared_ptr() const {return a_object;};
            Graphic::Graphic_Physic* physic_object() const {return a_physic_object.get();};
            void set_texture_scale_x(double new_texture_scale_x){a_texture_scale_x = new_texture_scale_x;};
            void set_texture_scale_y(double new_texture_scale_y){a_texture_scale_y = new_texture_scale_y;};
            scls::_Window_Advanced_Struct* window_struct()const{return &a_object.get()->window_struct();};

            //******************
            // Hierarchy functions
            //******************

            // Enables / disables physic
            virtual void disable_physic(){if(a_physic_object.get() != 0){a_physic_object.get()->delete_object();}a_physic_object.reset();};
            virtual void enable_physic(){};

        private:
            // Attached graphic
            Graphic_Object* a_graphic_object = 0;
            // GUI object
            std::shared_ptr<scls::GUI_Object> a_object;

            //******************
            //
            // Physic handling
            //
            //******************

            // Physic object of this object
            std::shared_ptr<Graphic::Graphic_Physic> a_physic_object;

            //******************
            //
            // Texture handling
            //
            //******************

            // Texture scale X / Y
            double a_texture_scale_x = 1;double a_texture_scale_y = 1;
        };

        //******************
        //
        // Graphic_Object handling
        //
        //******************

        // Graphic constructor
        Graphic_Object(scls::_Window_Advanced_Struct& window, std::string name, std::weak_ptr<scls::GUI_Object> parent);

        // Function called after resizing the window
        virtual void after_resizing(){update_texture();if(a_datas.get()->background_texture()!=0){create_background_texture();}};
        // Renders the object
        virtual void render(bool render_children, glm::vec3 scale_multiplier);
        // Soft resets the object
        virtual void soft_reset();
        // Updates the object
        virtual void update();
        virtual void update_event();
        virtual void update_event(double needed_delta_time);
        virtual void update_texture();

        // Creates the background texture
        void create_background_texture();
        void create_background_texture(int width, int height);
        void create_background_texture(std::string path);
        void create_background_texture(std::string path, int width, int height);

        // Adds a function to the graphic
        void add_function(std::shared_ptr<Function_Studied> function_studied){a_datas.get()->add_function(function_studied);};
        // Resets the object
        void reset(){a_datas.get()->reset();};
        // Returns the image of the graphic
        std::shared_ptr<scls::__Image_Base> to_image(){return a_datas.get()->to_image(width_in_pixel(), height_in_pixel());};
        bool use_image() const {return (a_datas.get()->draw_base() && a_datas.get()->draw_sub_bases()) || (a_datas.get()->objects().size() > 0 || a_datas.get()->texts().size() > 0 || a_datas.get()->vectors().size() > 0);};

        // Handle circles
        // Creates a new circle in the graphic
        template <typename T> std::shared_ptr<T> new_circle(std::string circle_name, double x, double y, double radius){return a_datas.get()->new_circle<T>(circle_name, x, y, radius);};
        template <typename T> std::shared_ptr<T> new_circle(std::string circle_name, scls::Point_2D center, double radius){return a_datas.get()->new_circle<T>(circle_name, center, radius);};
        template <typename T> std::shared_ptr<T> new_circle(std::string circle_name){return a_datas.get()->new_circle<T>(circle_name);};
        // Removes circle from the graphic
        std::shared_ptr<Circle> remove_circle(std::string circle_name){return a_datas.get()->remove_circle(circle_name);};

        // Handle forms
        // Adds a forms to the graphic
        void add_form(std::shared_ptr<Form_2D> needed_formd_2d){a_datas.get()->add_form(needed_formd_2d);};

        // Handle points
        // Adds a points to the graphic
        void add_point(std::shared_ptr<Point_2D> needed_point){a_datas.get()->add_point(needed_point);};
        // Creates and returns a new point in the graphic
        std::shared_ptr<Point_2D> new_point(std::string name, double x, double y){return a_datas.get()->new_point(name, x, y);};
        std::shared_ptr<Point_2D> new_point(std::string name, scls::Point_2D needed_point){return a_datas.get()->new_point(name, needed_point.x(), needed_point.y());};

        // Handle vectors
        // Adds a vector to the graphic
        void add_vector(Point_2D needed_vector){a_datas.get()->add_vector(needed_vector);};
        void add_vector(scls::Fraction x, scls::Fraction y){a_datas.get()->add_vector(Point_2D(graphic_base_shared_ptr(), std::string(), x.to_double(), y.to_double()));};
        // Draws a vector on the graphic
        void draw_vector(Point_2D* needed_point, std::shared_ptr<scls::__Image_Base> to_return){a_datas.get()->draw_vector(needed_point, to_return);};

        // Creates and returns a form
        std::shared_ptr<Form_2D> new_form(std::string name){return a_datas.get()->new_form<Form_2D>(name);};
        // Creates and returns a rect / square (and its point)
        std::shared_ptr<Form_2D> new_rect(std::string name, __Graphic_Object_Base* parent, double x, double y, double width, double height){return a_datas.get()->new_rect(name, parent, x, y, width, height);};
        std::shared_ptr<Form_2D> new_rect(std::string name, double x, double y, double width, double height){return a_datas.get()->new_rect(name, x, y, width, height);};

        // Handle other object
        // Adds a new GUI Object
        void add_other_object(std::shared_ptr<Graphic_GUI_Object> object){object.get()->set_this_object(object);a_gui_objects.push_back(object);};
        // Creates a new GUI object
        template <typename T = Graphic_GUI_Object, typename G = scls::GUI_Object> std::shared_ptr<T> new_other_object(std::string other_name){std::shared_ptr<scls::GUI_Object>to_return=*new_object<G>(other_name);std::shared_ptr<T>object=std::make_shared<T>(this,to_return);add_other_object(object);return object;};

        // Annoying functions to draw the image
        int graphic_x_to_pixel_x(double x, int needed_width){return a_datas.get()->graphic_x_to_pixel_x(x, needed_width);};
        int graphic_x_to_pixel_x(scls::Fraction x, int needed_width){return a_datas.get()->graphic_x_to_pixel_x(x, needed_width);};
        int graphic_x_to_pixel_x(double x, std::shared_ptr<scls::__Image_Base>& needed_image){return a_datas.get()->graphic_x_to_pixel_x(x, needed_image);};
        int graphic_x_to_pixel_x(scls::Fraction x, std::shared_ptr<scls::__Image_Base>& needed_image){return a_datas.get()->graphic_x_to_pixel_x(x, needed_image);};
        int graphic_y_to_pixel_y(double y, int needed_height){return a_datas.get()->graphic_y_to_pixel_y(y, needed_height);};
        int graphic_y_to_pixel_y(scls::Fraction y, int needed_height){return a_datas.get()->graphic_y_to_pixel_y(y, needed_height);};
        int graphic_y_to_pixel_y(double y, std::shared_ptr<scls::__Image_Base>& needed_image){return a_datas.get()->graphic_y_to_pixel_y(y, needed_image);};
        int graphic_y_to_pixel_y(scls::Fraction y, std::shared_ptr<scls::__Image_Base>& needed_image){return a_datas.get()->graphic_y_to_pixel_y(y, needed_image);};
        int graphic_y_to_pixel_y_inversed(double y, int needed_height){return a_datas.get()->graphic_y_to_pixel_y_inversed(y, needed_height);};
        int graphic_y_to_pixel_y_inversed(scls::Fraction y, int needed_height){return a_datas.get()->graphic_y_to_pixel_y_inversed(y, needed_height);};
        int graphic_y_to_pixel_y_inversed(double y, std::shared_ptr<scls::__Image_Base>& needed_image){return a_datas.get()->graphic_y_to_pixel_y_inversed(y, needed_image);};
        int graphic_y_to_pixel_y_inversed(scls::Fraction y, std::shared_ptr<scls::__Image_Base>& needed_image){return a_datas.get()->graphic_y_to_pixel_y_inversed(y, needed_image);};
        scls::Fraction pixel_x_to_graphic_x(int x, int needed_width){return a_datas.get()->pixel_x_to_graphic_x(x, needed_width);};
        scls::Fraction pixel_x_to_graphic_x(int x, std::shared_ptr<scls::__Image_Base>& needed_image){return a_datas.get()->pixel_x_to_graphic_x(x, needed_image);};
        scls::Fraction pixel_y_to_graphic_y(int y, int needed_height){return a_datas.get()->pixel_y_to_graphic_y(y, needed_height);};
        scls::Fraction pixel_y_to_graphic_y(int y, std::shared_ptr<scls::__Image_Base>& needed_image){return a_datas.get()->pixel_y_to_graphic_y(y, needed_image);};

        // Create a new graphic
        template <typename T> void set_datas(){a_datas = T::new_graphic(&window_struct());};

        // Getters and setters
        std::vector<std::shared_ptr<Circle>>& circles(){return a_datas.get()->circles();};
        std::vector<std::shared_ptr<__Graphic_Object_Base>>& created_objects_at_click_this_frame(){return a_created_objects_at_click_this_frame;};
        Form_2D* current_form_2d() const {return a_current_form_2d.get();};
        bool draw_base() const {return a_datas.get()->draw_base();};
        bool draw_sub_bases() const {return a_datas.get()->draw_sub_bases();};
        pleos::Text_Environment* environment() const {return graphic()->environment();};
        Graphic* graphic() const {return a_datas.get();};
        std::shared_ptr<Graphic_Base> graphic_base_shared_ptr() {return graphic()->graphic_base_shared_ptr();};
        std::shared_ptr<Graphic> graphic_shared_ptr() {return a_datas;};
        std::vector<std::shared_ptr<Graphic_GUI_Object>>& gui_objects(){return a_gui_objects;};
        scls::Fraction middle_x() const {return a_datas.get()->middle_x();};
        void middle_x_add(double value) {a_datas.get()->middle_x_add(value);};
        scls::Fraction middle_y() const {return a_datas.get()->middle_y();};
        void middle_y_add(double value) {a_datas.get()->middle_y_add(value);};
        std::vector<std::shared_ptr<__Graphic_Object_Base>>& objects(){return a_datas.get()->objects();};
        int operation_at_click() const {return a_operation_at_click;};
        double pixel_by_case_x() const {return a_datas.get()->pixel_by_case_x();};
        void pixel_by_case_x_add(double value) const {a_datas.get()->pixel_by_case_x_add(value);};
        double pixel_by_case_y() const {return a_datas.get()->pixel_by_case_y();};
        void pixel_by_case_y_add(double value) const {a_datas.get()->pixel_by_case_y_add(value);};
        std::vector<std::shared_ptr<Point_2D>>& points(){return a_datas.get()->points();};
        void set_draw_base(bool new_draw_base) {a_datas.get()->set_draw_base(new_draw_base);};
        void set_draw_sub_bases(bool new_draw_sub_bases) {a_datas.get()->set_draw_sub_bases(new_draw_sub_bases);};
        void set_operation_at_click(int new_operation_at_click) {a_operation_at_click = new_operation_at_click;};
        void set_update_physic_with_events(bool new_update_physic_with_events){a_update_physic_with_events = new_update_physic_with_events;};
        bool update_physic_with_events() const {return a_update_physic_with_events;};
        std::vector<std::shared_ptr<Point_2D>>& vectors(){return a_datas.get()->vectors();};

        //******************
        //
        // Physic handling
        //
        //******************

        // Handles the removing of a physic object
        void delete_physic_object(Graphic::Graphic_Physic* to_delete);
        // Loads 100 X 100 physic map
        void load_physic_map(int middle_loading_x, int middle_loading_y){a_datas.get()->load_physic_map(middle_loading_x, middle_loading_y);};
        // Returns a physic case by its coordinates
        scls::Physic_Case* physic_case(int x, int y){return a_datas.get()->physic_case(x, y);};
        // Returns a converted physic object
        Graphic::Graphic_Physic* physic_object(int position){return a_datas.get()->physic_object(position);};
        // Updates the physic
        int update_physic(double multiplier);

        // Getters and setters
        std::vector<std::shared_ptr<scls::Physic_Object>>& physic_objects(){return a_datas.get()->physic_objects();};

    private:

        // Datas about the graphic
        std::shared_ptr<Graphic> a_datas = Graphic::new_graphic();
        // Other object in the graphic
        std::vector<std::shared_ptr<Graphic_GUI_Object>> a_gui_objects;
        // If the physic should be updated with the events
        bool a_update_physic_with_events = true;

        // Created objects at click
        std::vector<std::shared_ptr<__Graphic_Object_Base>> a_created_objects_at_click_this_frame;
        // Operation to do at click
        int a_operation_at_click = PLEOS_OPERATION_NOTHING;

        // Current object
        std::shared_ptr<Form_2D> a_current_form_2d;
    };

    // Creates a graphic from XML
    std::shared_ptr<Graphic> graphic_from_xml(std::shared_ptr<scls::XML_Text_Base> xml, scls::Text_Style needed_style, int& graphic_width_in_pixel, int& graphic_height_in_pixel);
    scls::Image graphic_image_from_xml(std::shared_ptr<scls::XML_Text_Base> xml, scls::Text_Style needed_style);

    //******************
    //
    // Set class
    //
    //******************

    class Set : public Graphic::Graphic_Base_Object {
        // Class representing a graphic set in pleos
    public:
        // Set constructor
        Set(std::weak_ptr<Graphic> graphic):Graphic::Graphic_Base_Object(graphic){};

        // Add an element
        void add_element(std::shared_ptr<Graphic::Graphic_Text> element){a_elements.push_back(element);};
        // Returns a precise elements
        Graphic::Graphic_Text* element(int position) const {return a_elements.at(position % a_elements.size()).get();};

        // Getters and setters
        int cardinal() const {return a_elements.size();};
        std::vector<std::shared_ptr<Graphic::Graphic_Text>>& elements() {return a_elements;};
    private:
        // Elements of the set
        std::vector<std::shared_ptr<Graphic::Graphic_Text>> a_elements;
    };
}

#endif // PLEOS_GRAPHIC
