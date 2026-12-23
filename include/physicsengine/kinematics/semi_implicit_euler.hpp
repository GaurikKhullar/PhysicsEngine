#ifndef SEMI_IMPLICIT_EULER_HPP
#define SEMI_IMPLICIT_EULER_HPP

void semi_implicit_euler(object& o, double dt){
    // dont bother for stationary objects
    if (o.is_stationary) return;
    // update velocity using acceleration
    o.velocity = vec2d_sum(o.velocity, mul_vec_scal(o.acceleration, dt));
    // update position with the new velocity 
    o.position = vec2d_sum(o.position, mul_vec_scal(o.velocity, dt));
}

#endif