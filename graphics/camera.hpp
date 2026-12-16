struct Camera {
    constexpr static glm::vec3 I = {1, 0, 0};
    constexpr static glm::vec3 J = {0, 1, 0};
    constexpr static glm::vec3 K = {0, 0, 1};
    constexpr static float sensitivity = 0.05f;

    glm::vec3 direction = I;
    glm::vec3 up        = J;
    glm::vec3 right     = K;

    glm::vec3* p_position;

    glm::mat4* p_projection = nullptr;
    glm::mat4* p_view       = nullptr;

    float dg_pitch = 0, dg_yaw = 0;

    void create(glm::mat4& view, glm::mat4& projection, float window_aspect, glm::vec3 target, glm::vec3& origin);
    void update(float mouse_x, float mouse_y);
    void set_directions();
};

void Camera::create(glm::mat4& view, glm::mat4& projection, float window_aspect, glm::vec3 target, glm::vec3& origin) {
    this->p_projection = &projection;
    this->p_view       = &view;
    this->p_position   = &origin;

    projection = glm::inverse(glm::perspective(glm::radians(60.f), window_aspect, 0.1f, 100.f));
    projection[1][1] *= -1;

    view = glm::lookAt(origin, target, J);

    this->set_directions();

    view = glm::transpose(view);
}

void Camera::update(float mouse_x, float mouse_y) {
    static float l_x = mouse_x, l_y = mouse_y;

    this->dg_pitch += (mouse_x - l_x) * this->sensitivity;
    this->dg_yaw    = glm::clamp(this->dg_yaw + (mouse_y - l_y) * this->sensitivity, -89.f, 89.f);

    float r_pitch = glm::radians(this->dg_pitch);
    float r_yaw   = glm::radians(this->dg_yaw);

    glm::mat4 rotation = glm::rotate(glm::mat4(1), r_yaw, I) * glm::rotate(glm::mat4(1), r_pitch, J);

    *this->p_view = glm::translate(rotation, -*this->p_position);

    this->set_directions();

    *this->p_view = glm::transpose(*this->p_view);

    l_x = mouse_x;
    l_y = mouse_y;
}

void Camera::set_directions() {
    glm::mat4& view = *this->p_view;

    this->direction = -glm::normalize(glm::vec3(view[0][2], view[1][2], view[2][2]));
    this->up        = glm::normalize(glm::vec3(view[0][1], view[1][1], view[2][1]));
    this->right     = -glm::normalize(glm::vec3(view[0][0], view[1][0], view[2][0]));
}