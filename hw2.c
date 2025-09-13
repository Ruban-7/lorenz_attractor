#ifdef _WIN32
#include <windows.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#else
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#endif
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

double sigma = 10.0;
double rho = 28.0;
double beta = 8.0/3.0;


double dt = 0.001;
int max_points = 10000;

double x = 1.0, y = 1.0, z = 1.0;

typedef struct {
    double x, y, z;
} Point;

Point* trajectory;
int num_points = 0;

double camera_x = 100, camera_y = 50, camera_z = 100;
double look_x = 0, look_y = 0, look_z = 0;
double up_x = 0, up_y = 1, up_z = 0;

int mouse_x, mouse_y;
int mouse_button = -1;

int window_width = 800;
int window_height = 600;

int animate = 1;
int show_trail = 1;

void lorenz_step() {
    double dx = sigma * (y - x);
    double dy = x * (rho - z) - y;
    double dz = x * y - beta * z;
    
    x += dx * dt;
    y += dy * dt;
    z += dz * dt;
}
void add_point() {
    if (num_points < max_points) {
        trajectory[num_points].x = x;
        trajectory[num_points].y = y;
        trajectory[num_points].z = z;
        num_points++;
    } 
    else {
        for (int i = 0; i < max_points - 1; i++) {
            trajectory[i] = trajectory[i + 1];
        }
        trajectory[max_points - 1].x = x;
        trajectory[max_points - 1].y = y;
        trajectory[max_points - 1].z = z;
    }
}

void init_gl() {
    glClearColor(0.1, 0.0, 0.0, 1.0);  
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LINE_SMOOTH);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glLineWidth(3.0);
}

void draw_axes() {
    glBegin(GL_LINES);

    glColor3f(1.0, 0.3, 0.0);
    glVertex3f(0, 0, 0);
    glVertex3f(35,0, 0);

    glColor3f(1.0, 0.6, 0.0);
    glVertex3f(0, 0, 0);
    glVertex3f(0, 35, 0);
    
    glColor3f(1.0, 1.0, 0.0);
    glVertex3f(0, 0, 0);
    glVertex3f(0, 0, 35);
    
    glEnd();

    glColor3f(1.0, 0.3, 0.0);
    glRasterPos3f(38, 0, 0);
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, 'X');
    
    glColor3f(1.0, 0.6, 0.0); 
    glRasterPos3f(0, 38, 0);
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, 'Y');
    
    glColor3f(1.0, 1.0, 0.0); 
    glRasterPos3f(0, 0, 38);
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, 'Z');
}

void draw_trajectory() {
    if (num_points < 2) return;
    
    glBegin(GL_LINE_STRIP);
    
    for (int i = 0; i < num_points; i++) {
        double alpha = (double)i / num_points;
    
        if (alpha < 0.25) {
            double t = alpha / 0.25;
            glColor4f(0.3 + 0.7 * t, 0.0, 0.0, 0.9);
        } 
        else if (alpha < 0.5) {
            double t = (alpha - 0.25) / 0.25;
            glColor4f(1.0, 0.3 * t, 0.0, 0.9);
        }
        else if (alpha < 0.75) {
            double t = (alpha - 0.5) / 0.25;
            glColor4f(1.0, 0.3 + 0.4 * t, 0.0, 0.9);
        } 
        else {
            double t = (alpha - 0.75) / 0.25;
            glColor4f(1.0, 0.7 + 0.3 * t, 0.3 * t, 0.9);
        }
        
        glVertex3f(trajectory[i].x, trajectory[i].y, trajectory[i].z);
    }
    
    glEnd();
}

void draw_current_position() {
    glPushMatrix();
    glTranslatef(x, y, z);
    
    glColor4f(1.0, 0.8, 0.0, 0.3);
    glutSolidSphere(1.2, 12, 12);
    
    glColor4f(1.0, 0.6, 0.0, 0.6);
    glutSolidSphere(0.8, 12, 12);
    
    glColor3f(1.0, 1.0, 0.8);
    glutSolidSphere(0.4, 12, 12);
    
    glPopMatrix();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(camera_x, camera_y, camera_z,
              look_x, look_y, look_z,
              up_x, up_y, up_z);
    
    draw_axes();
    if (show_trail) {
        draw_trajectory();
    }
    draw_current_position();
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0, window_width, 0, window_height, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    glColor3f(1.0, 1.0, 1.0);
    glRasterPos2f(10, window_height - 20);
    char info[200];
    sprintf(info, "Lorenz Attractor - sigma=%.1f, rho=%.1f, beta=%.3f",
            sigma, rho, beta);
    for (int i = 0; info[i]; i++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, info[i]);
    }
    
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glutSwapBuffers();
}
void reshape(int w, int h) {
    window_width = w;
    window_height = h;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (double)w / h, 1.0, 500.0);
    glMatrixMode(GL_MODELVIEW);
}
void mouse_motion(int mx, int my) {
    if (mouse_button == GLUT_LEFT_BUTTON) {
        double dx = mx - mouse_x;
        double dy = my - mouse_y;
        double angle_x = dx * 0.01;
        double angle_y = dy * 0.01;
        double cos_x = cos(angle_x);
        double sin_x = sin(angle_x);
        double new_camera_x = camera_x * cos_x - camera_z * sin_x;
        double new_camera_z = camera_x * sin_x + camera_z * cos_x;
        camera_x = new_camera_x;
        camera_z = new_camera_z;
        double cos_y = cos(angle_y);
        double sin_y = sin(angle_y);
        double new_camera_y = camera_y * cos_y - camera_z * sin_y;
        double new_camera_z2 = camera_y * sin_y + camera_z * cos_y;
        camera_y = new_camera_y;
        camera_z = new_camera_z2;
    } 
    else if (mouse_button == GLUT_RIGHT_BUTTON) {
        double dy = my - mouse_y;
        double zoom_factor = 1.0 + dy * 0.01;
        camera_x *= zoom_factor;
        camera_y *= zoom_factor;
        camera_z *= zoom_factor;
    }  
    mouse_x = mx;
    mouse_y = my;
    glutPostRedisplay();
}
void mouse_button_press(int button, int state, int mx, int my) {
    if (state == GLUT_DOWN) {
        mouse_button = button;
        mouse_x = mx;
        mouse_y = my;
    } else {
        mouse_button = -1;
    }
}
void keyboard(unsigned char key, int x, int y) {
    (void)x; (void)y; 
    switch (key) {
        case 'a':
        case 'A':
            animate = !animate;
            break;
        case 'r':
        case 'R':
            num_points = 0;
            x = 1.0; y = 1.0; z = 1.0;
            break;
        case 't':
        case 'T':
            show_trail = !show_trail;
            break;
        case '1':
            sigma += 1.0;
            break;
        case '2':
            sigma -= 1.0;
            break;
        case '3':
            rho += 1.0;
            break;
        case '4':
            rho -= 1.0;
            break;
        case '5':
            beta += 0.1;
            break;
        case '6':
            beta -= 0.1;
            break;
        case 'q':
        case 'Q':
        case 27: 
            exit(0);
            break;
    }
    if (sigma < 1.0) sigma = 1.0;
    if (sigma > 50.0) sigma = 50.0;
    if (rho < 1.0) rho = 1.0;
    if (rho > 100.0) rho = 100.0;
    if (beta < 0.1) beta = 0.1;
    if (beta > 10.0) beta = 10.0;
    
    glutPostRedisplay();
}


void idle() {
    if (animate) {
        lorenz_step();
        add_point();
        glutPostRedisplay();
    }
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Ruban Chakaravarthi Vairava Sundaram");
    trajectory = (Point*)malloc(max_points * sizeof(Point));
    if (!trajectory) {
        fprintf(stderr, "Failed to allocate memory for trajectory\n");
        return 1;
    }
    init_gl();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMouseFunc(mouse_button_press);
    glutMotionFunc(mouse_motion);
    glutKeyboardFunc(keyboard);
    glutIdleFunc(idle);
    glutMainLoop();
    
    free(trajectory);
    return 0;
}
