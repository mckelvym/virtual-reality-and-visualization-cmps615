// Class    	: CMPS515
// Assignment	: 3
// Name & CLID	: Mark McKelvy (jmm0468)

#ifndef CAMERA_H
#define CAMERA_H

class camera_t
{
public:
	camera_t ();
	void update_x_rotation_by (float val_);
	void update_y_rotation_by (float val_);
	void update_z_position_by (float val_);
	float get_x_rotation ();
	float get_y_rotation ();
	float get_z_position ();
private:
	float clamp (float val);
	float m_rotation_x;
	float m_rotation_y;
	float m_position_z;
};

#endif
