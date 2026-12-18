#include <gl\glut.h>
void draww()// draw a cube 
{
	glBegin(GL_LINE_LOOP);
		glColor3f(0.0, 0.0, 0.0);
		glVertex2f(0,0);
		glVertex2f(1,0);
		glVertex2f(1,1);
		glVertex2f(0,1);
		glEnd();
	
	glBegin(GL_LINE_LOOP);
		glColor3f(0.0, 0.0, 0.0);
		glVertex2f(-0.5,-0.5);
		glVertex2f(-0.5,0.5);
		glVertex2f(0.5,0.5);
		glVertex2f(0.5,-0.5);
		glEnd();

		glBegin(GL_LINES);
		glColor3f(0.0, 0.0, 0.0);
		glVertex2f(1.0,1.0);
		glVertex2f(0.5,0.5);
		glVertex2f(0.0,1.0);
		glVertex2f(-0.5,0.5);
		glVertex2f(0.0,0.0);
		glVertex2f(-0.5,-0.5);
		glVertex2f(1.0,0.0);
		glVertex2f(0.5,-0.5);
		glEnd();

}
void draw()
{
	glClear(GL_COLOR_BUFFER_BIT);
	glPushMatrix();
	draww();//draw cube

	glColor3f(0.0, 0.0, 0.0);
	glTranslatef(0.5,0.5,1.0);//translate it
	glutWireTeapot(.15);//draw teapot 
	glPopMatrix();

	glColor3f(0.0, 0.0, 0.0);
	glRotatef(70,1,1,1);
	glTranslatef(1.0,1.0,1.0);//translate it
	glutWireSphere(0.25,10,10);
	glPopMatrix();

	glColor3f(0.0, 0.0, 0.0);
	glRotatef(-20,-0.2,0.0,-1.0);
	glTranslatef(-0.2,0.0,-1.0);//translate it
	glutWireTorus(0.1,0.25,10,8);//draw Torus
	glPopMatrix();
	
	glScalef(0.5,0.5,0.5);
	glTranslatef(-1.6,-0.8,-1.0);//translate it
	draww();//draw cube
	glPopMatrix();
	
	glRotatef(100,0,-1.5,2);
	glTranslatef(0.1,-2,2.4);//translate it
	glScalef(0.3,0.3,0.3);
	glutWireDodecahedron();//draw Dodecahedron 
	glPopMatrix();

	glRotatef(70,0,-1.5,2);
	glScalef(0.3,0.3,0.3);
	glTranslatef(10,9,0);//translate it
	glutWireCone(6,4,7,9);//draw cone 
	glPopMatrix();

	GLUquadricObj *qobj=gluNewQuadric();
	gluQuadricDrawStyle(qobj,GLU_LINE);
	glRotatef(50,8,-15,-40);
	glTranslatef(-1,1.2,-33);//translate it
	gluCylinder(qobj,5,5,5,9,9);//draw Cylinder 
	
	glPopMatrix();
	glFlush();
}
void MyInit() 
{
	glClearColor(1.0, 1.0, 1.0, 0.0);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(-1, 2,- 4, 2);
}
void main(int argc, char *argv[])
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_RGBA);
	glutInitWindowPosition(0, 0);
	glutInitWindowSize(800, 600);
	glutCreateWindow("Computer Graphics Lab 2");
	glutDisplayFunc(draw);
	MyInit();
	glutMainLoop();
}