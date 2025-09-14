// gui.cc Lars Clausen,Luca Gubelmann V1 50% / 50%
#include <cairomm/context.h>
#include <iostream>
#include <cassert>
#include <chrono>
#include "gui.h"
#include "graphic_gui.h"

using namespace std;

enum Response
{
    CANCEL,
    OPEN,
    SAVE
};

// enum pour noms de boutons
enum ButtonName
{
    B_EXIT,
    B_OPEN,
    B_SAVE,
    B_RESTART,
    B_START,
    B_STEP
};

constexpr unsigned taille_dessin(500);

My_window::My_window(string file_name)
    : main_box(Gtk::Orientation::HORIZONTAL),
      panel_box(Gtk::Orientation::VERTICAL),
      command_box(Gtk::Orientation::VERTICAL),
      command_frame("General"),
      info_frame("Info : nombre de..."),
      activated(false),
      buttons({Gtk::Button("exit"), Gtk::Button("open"), Gtk::Button("save"),
               Gtk::Button("restart"), Gtk::Button("start"), Gtk::Button("step")}),
      checks({Gtk::CheckButton("Construction"), Gtk::CheckButton("Guidage")}),
      info_text({Gtk::Label("score:"),
                 Gtk::Label("particules:"),
                 Gtk::Label("faiseurs:"),
                 Gtk::Label("articulations:")}),
      previous_file_name(file_name),
      jeu(),
      last_mouse_pos(1,1)
{
    set_title("Linked-Crossing Challenge");
    set_child(main_box);
    main_box.append(panel_box);
    main_box.append(drawing);
    panel_box.append(command_frame);
    panel_box.append(info_frame);

    set_commands();
    set_key_controller();
    set_mouse_controller();
    set_infos();
    set_drawing();
    set_jeu(file_name);
    
}

void My_window::set_commands()
{
    command_frame.set_child(command_box);
    for (auto &button : buttons)
    {
        command_box.append(button);
        button.set_margin(1);
    }
    for (auto &check : checks)
    {
        command_box.append(check);
        check.set_margin(1);
    }

    buttons[B_EXIT].signal_clicked().connect(sigc::mem_fun(*this,
                                                        &My_window::exit_clicked));
    buttons[B_OPEN].signal_clicked().connect(sigc::mem_fun(*this,
                                                        &My_window::open_clicked));
    buttons[B_SAVE].signal_clicked().connect(sigc::mem_fun(*this,
                                                        &My_window::save_clicked));
    buttons[B_RESTART].signal_clicked().connect(sigc::mem_fun(*this,
                                                        &My_window::restart_clicked));
    buttons[B_START].signal_clicked().connect(sigc::mem_fun(*this,
                                                        &My_window::start_clicked));
    buttons[B_STEP].signal_clicked().connect(sigc::mem_fun(*this,
                                                        &My_window::step_clicked));
    checks[0].set_active(true);
    checks[0].set_group(checks[1]);
    checks[0].signal_toggled().connect(sigc::mem_fun(*this,
                                                     &My_window::build_clicked));
    checks[1].signal_toggled().connect(sigc::mem_fun(*this,
                                                     &My_window::guide_clicked));
}

void My_window::exit_clicked()
{
    hide();
}
void My_window::open_clicked()
{
    auto dialog = new Gtk::FileChooserDialog("Choose a text file",
                                             Gtk::FileChooserDialog::Action::OPEN);
    set_dialog(dialog);
}
void My_window::save_clicked()
{
    auto dialog = new Gtk::FileChooserDialog("Choose a text file",
                                             Gtk::FileChooserDialog::Action::SAVE);
    set_dialog(dialog);
}
void My_window::restart_clicked()
{
    set_jeu(previous_file_name);
    if (jeu.getStatus() == ONGOING)
    {
        buttons[B_START].set_sensitive(true);
        buttons[B_STEP].set_sensitive(true);
        checks[0].set_sensitive(true);
        checks[1].set_sensitive(true);
    }
}
void My_window::start_clicked()
{
    if (activated) // variable d'état: true si le jeu est en cours
    {
        loop_conn.disconnect();
        activated = false;
        buttons[B_EXIT].set_sensitive(true);
        buttons[B_OPEN].set_sensitive(true);
        buttons[B_SAVE].set_sensitive(true);
        buttons[B_RESTART].set_sensitive(true);
        buttons[B_START].set_label("start");
        buttons[B_STEP].set_sensitive(true);
    }
    else
    {
        if (jeu.getStatus() != ONGOING)
            return;
        loop_conn = Glib::signal_timeout().connect(sigc::mem_fun(*this,
                                                                &My_window::loop),25);
        activated = true;
        buttons[B_EXIT].set_sensitive(false);
        buttons[B_OPEN].set_sensitive(false);
        buttons[B_SAVE].set_sensitive(false);
        buttons[B_RESTART].set_sensitive(false);
        buttons[B_START].set_label("stop");
        buttons[B_STEP].set_sensitive(false);
    }
}
void My_window::step_clicked()
{
    update();
}
void My_window::build_clicked()
{
    jeu.setMode(CONSTRUCTION);
}
void My_window::guide_clicked()
{
    jeu.setMode(GUIDAGE);
}
void My_window::set_key_controller()
{
    auto contr = Gtk::EventControllerKey::create();
    contr->signal_key_pressed().connect(sigc::mem_fun(*this, &My_window::key_pressed),
                                        false);
    add_controller(contr);
}
bool My_window::key_pressed(guint keyval, guint keycode, Gdk::ModifierType state)
{
    switch (keyval)
    {
    case '1':
        if (buttons[B_STEP].is_sensitive())
        {
            step_clicked();
            return true;
        }
        break;
    case 's':
        if (buttons[B_START].is_sensitive())
        {
            start_clicked();
            return true;
        }
        break;
    case 'r':
        if (buttons[B_RESTART].is_sensitive())
        {
            restart_clicked();
            return true;
        }
        break;
    default:
        return false;
    }
    return false;
}

void My_window::set_dialog(Gtk::FileChooserDialog *dialog)
{
    dialog->set_modal(true);
    dialog->set_transient_for(*this);
    dialog->set_select_multiple(false);
    dialog->signal_response().connect(sigc::bind(
        sigc::mem_fun(*this, &My_window::dialog_response), dialog));

    dialog->add_button("_Cancel", CANCEL);
    switch (dialog->get_action())
    {
    case Gtk::FileChooserDialog::Action::OPEN:
        dialog->add_button("_Open", OPEN);
        break;
    case Gtk::FileChooserDialog::Action::SAVE:
        dialog->add_button("_Save", SAVE);
        break;
    default:
        break;
    }

    auto filter_text = Gtk::FileFilter::create();
    filter_text->set_name("Text files");
    filter_text->add_pattern("*.txt");
    dialog->add_filter(filter_text);

    auto filter_any = Gtk::FileFilter::create();
    filter_any->set_name("Any files");
    filter_any->add_pattern("*");
    dialog->add_filter(filter_any);

    dialog->show();
}
void My_window::dialog_response(int response, Gtk::FileChooserDialog *dialog)
{
    string file_name = "";
    if (dialog->get_file())
    {
        file_name = dialog->get_file()->get_path();
        if (file_name.size() < 4 or file_name.substr(file_name.size() - 4) != ".txt")
        {
            file_name = "";
        }
    }
    switch (response)
    {
    case CANCEL:
        dialog->hide();
        break;
    case OPEN:
        if (file_name != "")
        {
            set_jeu(file_name);
            dialog->hide();
        }
        break;
    case SAVE:
        if (file_name != "")
        {
            jeu.saveToFile(file_name);
            dialog->hide();
        }
        break;
    default:
        break;
    }
}

bool My_window::loop()
{
    if (activated) {
        update();
        return true;
    }
    return false;
}
void My_window::update()
{
    if (jeu.getScore() <= 0) {
        jeu.setStatus(LOST);
        cout << "GAME OVER: You Lost!" << endl;
    }
    else {
        jeu.setScore(jeu.getScore() - 1);
    }

    jeu.updateParticules();
    jeu.updateFaiseurs();

    if(jeu.getMode() == GUIDAGE && !jeu.getChaine().getArticulations().empty()){      
        jeu.guidageLogic();
    }
    update_capture_center();
    update_infos();
    drawing.queue_draw();

    if (jeu.getStatus() != ONGOING) {
        buttons[B_EXIT].set_sensitive(true);
        buttons[B_OPEN].set_sensitive(true);
        buttons[B_RESTART].set_sensitive(true);
        buttons[B_START].set_label("start");

        buttons[B_SAVE].set_sensitive(false);
        buttons[B_START].set_sensitive(false);
        buttons[B_STEP].set_sensitive(false);

        checks[0].set_active(true);
        checks[0].set_sensitive(false);
        checks[1].set_sensitive(false);
        activated = false;
        loop_conn.disconnect();
    }
}

void My_window::set_infos()
{
    info_frame.set_child(info_grid);
    info_grid.set_column_homogeneous(true);
    for (size_t i(0); i < info_text.size(); ++i) {
        info_grid.attach(info_text[i], 0, i, 1, 1);
        info_grid.attach(info_value[i], 1, i, 1, 1);
        info_text[i].set_halign(Gtk::Align::START);
        info_value[i].set_halign(Gtk::Align::END);
        info_text[i].set_margin(3);
        info_value[i].set_margin(3);
    }
}
void My_window::update_infos()
{
    // remplacer affichage par votre code
    info_value[0].set_text(to_string(jeu.getScore()));
    info_value[1].set_text(to_string(jeu.getParts().size()));
    info_value[2].set_text(to_string(jeu.getFas().size()));
    info_value[3].set_text(to_string
        (jeu.getChaine().getArticulations().size()));
}

void My_window::set_drawing()
{
    drawing.set_content_width(taille_dessin);
    drawing.set_content_height(taille_dessin);
    drawing.set_expand();
    drawing.set_draw_func(sigc::mem_fun(*this, &My_window::on_draw));
}
void My_window::on_draw(const Cairo::RefPtr<Cairo::Context> &cr,
                        int width, int height)
{
    if(!file_valid) return;

    graphic_set_context(cr);
    double side(min(width, height));
    cr->translate(width / 2, height / 2);
    cr->scale(side / (2 * r_max), -side / (2 * r_max));

    jeu.draw();

    if (jeu.getChaine().getArticulations().empty() && 
        jeu.getStatus() == ONGOING)
    {
        tools_draw_circle(capture_center, r_capture, RED, false, GREY);
        // dessin du but
        Vecteur v_origin_to_capture_center(jeu.getArena().getOrigin(),
            capture_center);
        Vecteur v_opposite_direction = v_origin_to_capture_center * -1.0;
        S2d temp_but = findArenaIntersection(v_opposite_direction,
            jeu.getArena());
        tools_draw_circle(temp_but, r_viz, BLACK, true, BLACK);
    }
}

void My_window::set_mouse_controller()
{
    auto left_click = Gtk::GestureClick::create();
    auto right_click = Gtk::GestureClick::create();
    auto move = Gtk::EventControllerMotion::create();

    left_click->set_button(GDK_BUTTON_PRIMARY);
    right_click->set_button(GDK_BUTTON_SECONDARY);

    left_click->signal_pressed().connect(
        sigc::mem_fun(*this, &My_window::on_drawing_left_click));
    right_click->signal_pressed().connect(
        sigc::mem_fun(*this, &My_window::on_drawing_right_click));
    move->signal_motion().connect(
        sigc::mem_fun(*this, &My_window::on_drawing_move));

    drawing.add_controller(left_click);
    drawing.add_controller(right_click);
    drawing.add_controller(move);
}

// cette fonction convertit l'entrée pos contenant les coordonnées (x,y) de la 
// souris
// dans l'espace GTKmm vers l'espace du Modèle => sortie de la fonction.
S2d My_window::scaled(S2d const &pos) const
{
    int width = drawing.get_width();
    int height = drawing.get_height();
    double ratio((2 * r_max) / min(width, height));
    return {ratio * (-width / 2 + pos.x),
            ratio * (height / 2 - pos.y)};
}

void My_window::on_drawing_left_click(int n_press, double x, double y)
{
    jeu.setMode(CONSTRUCTION);
    checks[0].set_active(true);
    checks[1].set_active(false);

    if(jeu.getStatus() != ONGOING) return;
    
    size_t index;
    int nb_parts_in(0);
    S2d hitPos;
    double r2 = r_capture * r_capture;
    const auto& parts = jeu.getParts();

    for (size_t i = 0; i < parts.size(); ++i) {
        const S2d& p = parts[i].getPos();
        double dx = p.x - capture_center.x;
        double dy = p.y - capture_center.y;

        if (dx * dx + dy * dy <= r2){
            ++nb_parts_in;
            hitPos = p;
            index = i;
            if(nb_parts_in > 1) break;
        }
    }

    if(nb_parts_in == 1) {
        jeu.removePart(index);
        jeu.updateChaine(hitPos);
        capture_center = hitPos;  // important 
    }
    if(!activated) update();
}
void My_window::calculate_intermediate_goal(const S2d& current_mouse) {
    Chaine &chaine = jeu.getChaine();
    vector<S2d>& arts = chaine.getArticulations();
    S2d but_intermediaire;

    if (arts.empty()) {
        S2d origin = jeu.getArena().getOrigin();
        Vecteur dir(origin, current_mouse);
        capture_center = findArenaIntersection(dir, jeu.getArena());
        // On cherche l'intersection entre la direction et l'arène
    } else {
        Vecteur effector_to_mouse(arts.back(), current_mouse);
        if(effector_to_mouse.getNorme() > r_capture){
            but_intermediaire = arts.back() +(effector_to_mouse.unitaire()*r_capture);
        } else {
            but_intermediaire = current_mouse;
        }
        capture_center = arts.back();
        jeu.setButIntGuidage(but_intermediaire);
    }
}

void My_window::on_drawing_right_click(int n_press, double x, double y)
{
    if(jeu.getStatus() != ONGOING) return;
    jeu.setMode(GUIDAGE);
    S2d current_mouse = scaled({x, y});
    calculate_intermediate_goal(current_mouse);
    checks[1].set_active(true);
    checks[0].set_active(false);
    if(!activated) update();
}

void My_window::on_drawing_move(double x, double y) {

    if (jeu.getStatus() != ONGOING) return;

    S2d current_mouse = scaled({x, y});
    Chaine &chaine = jeu.getChaine();
    vector<S2d>& arts = chaine.getArticulations();

    if(jeu.getMode() == CONSTRUCTION) {

        if (arts.empty()) {
            S2d origin = jeu.getArena().getOrigin();
            Vecteur dir(origin, current_mouse);
            capture_center = findArenaIntersection(dir, jeu.getArena());
        } else {
            capture_center = arts.back();
        }
        
    } else {
        calculate_intermediate_goal(current_mouse);
    }
    last_mouse_pos = current_mouse;
    mouse_moved = true;
    drawing.queue_draw();
}

void My_window::set_jeu(string file_name)
{
    Vecteur construction(jeu.getArena().getOrigin(),last_mouse_pos);
    capture_center  = findArenaIntersection(construction,jeu.getArena());

    jeu.clear();
    if (jeu.test(file_name))
    {
        file_valid = true;
        previous_file_name = file_name;
        buttons[2].set_sensitive(true);
        buttons[4].set_sensitive(true);
        buttons[5].set_sensitive(true);
        checks[0].set_sensitive(true);
        checks[1].set_sensitive(true);
        switch (jeu.getMode()) // voir jeu.h
        {
        case CONSTRUCTION:
            checks[0].set_active(true);
            break;
        case GUIDAGE:
            checks[1].set_active(true);
            break;
        }
        cout << "Valid File" << endl;
        jeu.setStatus(ONGOING);
    }
    else
    {
        file_valid = false;
        jeu.clear();
        buttons[2].set_sensitive(false);
        buttons[4].set_sensitive(false);
        buttons[5].set_sensitive(false); 
        checks[0].set_active(true);
        checks[0].set_sensitive(false);
        checks[1].set_sensitive(false);
        cout << "Invalid File" << endl;
    }
    update_infos();
    drawing.queue_draw();
}
void My_window::update_capture_center() {
    Chaine& chaine = jeu.getChaine();
    
    if (chaine.getArticulations().empty() && 
        mouse_moved && jeu.getMode() == CONSTRUCTION) {
            
        S2d origin = jeu.getArena().getOrigin();
        Vecteur dir(origin, last_mouse_pos); 
        capture_center = findArenaIntersection(dir, jeu.getArena());
    } 
    else if (!chaine.getArticulations().empty() && 
            (jeu.getMode() == CONSTRUCTION || jeu.getMode() == GUIDAGE)) {
        capture_center = chaine.getArticulations().back();
    }
}