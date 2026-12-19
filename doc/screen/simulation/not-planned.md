# 不做优化

本组共 106 个函数定义

[模块总览](report.md) · [逐文件覆盖](coverage.md)

## simulation/include/pcl/simulation/camera.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::simulation::Camera::Camera()` | [`simulation/include/pcl/simulation/camera.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/camera.h#L17) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::simulation::Camera::Camera(double x, double y, double z, double roll, double pitch, double yaw)` | [`simulation/include/pcl/simulation/camera.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/camera.h#L23) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `Eigen::Matrix4f pcl::simulation::Camera::getProjectionMatrix()` | [`simulation/include/pcl/simulation/camera.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/camera.h#L40) | — | 仅返回 `projection_matrix_` 的当前值。 |
| `double pcl::simulation::Camera::getX() const` | [`simulation/include/pcl/simulation/camera.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/camera.h#L46) | — | 仅返回 `x_` 的当前值。 |
| `void pcl::simulation::Camera::setX(double x)` | [`simulation/include/pcl/simulation/camera.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/camera.h#L51) | — | 本层调用 `updatePose`，没有独立的批量读写。 |
| `double pcl::simulation::Camera::getY() const` | [`simulation/include/pcl/simulation/camera.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/camera.h#L58) | — | 仅返回 `y_` 的当前值。 |
| `void pcl::simulation::Camera::setY(double y)` | [`simulation/include/pcl/simulation/camera.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/camera.h#L63) | — | 本层调用 `updatePose`，没有独立的批量读写。 |
| `double pcl::simulation::Camera::getZ() const` | [`simulation/include/pcl/simulation/camera.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/camera.h#L70) | — | 仅返回 `z_` 的当前值。 |
| `void pcl::simulation::Camera::setZ(double z)` | [`simulation/include/pcl/simulation/camera.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/camera.h#L75) | — | 本层调用 `updatePose`，没有独立的批量读写。 |
| `double pcl::simulation::Camera::getRoll() const` | [`simulation/include/pcl/simulation/camera.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/camera.h#L82) | — | 仅返回 `roll_` 的当前值。 |
| `void pcl::simulation::Camera::setRoll(double roll)` | [`simulation/include/pcl/simulation/camera.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/camera.h#L87) | — | 本层调用 `updatePose`，没有独立的批量读写。 |
| `double pcl::simulation::Camera::getPitch() const` | [`simulation/include/pcl/simulation/camera.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/camera.h#L94) | — | 仅返回 `pitch_` 的当前值。 |
| `void pcl::simulation::Camera::setPitch(double pitch)` | [`simulation/include/pcl/simulation/camera.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/camera.h#L99) | — | 本层调用 `updatePose`，没有独立的批量读写。 |
| `double pcl::simulation::Camera::getYaw() const` | [`simulation/include/pcl/simulation/camera.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/camera.h#L106) | — | 仅返回 `yaw_` 的当前值。 |
| `void pcl::simulation::Camera::setYaw(double yaw)` | [`simulation/include/pcl/simulation/camera.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/camera.h#L111) | — | 本层调用 `updatePose`，没有独立的批量读写。 |
| `Eigen::Isometry3d pcl::simulation::Camera::getPose() const` | [`simulation/include/pcl/simulation/camera.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/camera.h#L118) | — | 仅返回 `pose_` 的当前值。 |
| `void pcl::simulation::Camera::set(double x, double y, double z, double roll, double pitch, double yaw)` | [`simulation/include/pcl/simulation/camera.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/camera.h#L124) | — | 本层调用 `updatePose`，没有独立的批量读写。 |
| `Eigen::Vector3d pcl::simulation::Camera::getYPR() const` | [`simulation/include/pcl/simulation/camera.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/camera.h#L140) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |

## simulation/include/pcl/simulation/glsl_shader.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `simulation::gllib::Program::programId() const` | [`simulation/include/pcl/simulation/glsl_shader.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/glsl_shader.h#L97) | — | 直接返回单个成员、常量或对象引用 |

## simulation/include/pcl/simulation/model.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::simulation::Vertex::Vertex() = default` | [`simulation/include/pcl/simulation/model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/model.h#L37) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::simulation::Vertex::Vertex(Eigen::Vector3f pos, Eigen::Vector3f rgb)` | [`simulation/include/pcl/simulation/model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/model.h#L39) | — | 函数体为空，仅保留接口或初始化列表。 |

## simulation/include/pcl/simulation/range_likelihood.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `void pcl::simulation::RangeLikelihood::setCameraIntrinsicsParameters(int camera_width_in, int camera_height_in, float camera_fx_in, float camera_fy_in, float camera_cx_in, float camera_cy_in)` | [`simulation/include/pcl/simulation/range_likelihood.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/range_likelihood.h#L63) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::simulation::RangeLikelihood::getCameraIntrinsicsParameters(int& camera_width_in, int& camera_height_in, float& camera_fx_in, float& camera_fy_in, float& camera_cx_in, float& camera_cy_in) const` | [`simulation/include/pcl/simulation/range_likelihood.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/range_likelihood.h#L80) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::simulation::RangeLikelihood::setCostFunction(int which_cost_function_in)` | [`simulation/include/pcl/simulation/range_likelihood.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/range_likelihood.h#L97) | — | 仅更新 `which_cost_function_`，无逐项遍历。 |
| `void pcl::simulation::RangeLikelihood::setSigma(double sigma_in)` | [`simulation/include/pcl/simulation/range_likelihood.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/range_likelihood.h#L103) | — | 仅更新 `sigma_`，无逐项遍历。 |
| `void pcl::simulation::RangeLikelihood::setFloorProportion(double floor_proportion_in)` | [`simulation/include/pcl/simulation/range_likelihood.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/range_likelihood.h#L109) | — | 仅更新 `floor_proportion_`，无逐项遍历。 |
| `int pcl::simulation::RangeLikelihood::getRows() const` | [`simulation/include/pcl/simulation/range_likelihood.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/range_likelihood.h#L115) | — | 仅返回 `rows_` 的当前值。 |
| `int pcl::simulation::RangeLikelihood::getCols() const` | [`simulation/include/pcl/simulation/range_likelihood.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/range_likelihood.h#L121) | — | 仅返回 `cols_` 的当前值。 |
| `int pcl::simulation::RangeLikelihood::getRowHeight() const` | [`simulation/include/pcl/simulation/range_likelihood.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/range_likelihood.h#L127) | — | 仅返回 `row_height_` 的当前值。 |
| `int pcl::simulation::RangeLikelihood::getColWidth() const` | [`simulation/include/pcl/simulation/range_likelihood.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/range_likelihood.h#L133) | — | 仅返回 `col_width_` 的当前值。 |
| `int pcl::simulation::RangeLikelihood::getWidth() const` | [`simulation/include/pcl/simulation/range_likelihood.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/range_likelihood.h#L139) | — | 仅返回 `width_` 的当前值。 |
| `int pcl::simulation::RangeLikelihood::getHeight() const` | [`simulation/include/pcl/simulation/range_likelihood.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/range_likelihood.h#L145) | — | 仅返回 `height_` 的当前值。 |
| `void pcl::simulation::RangeLikelihood::setComputeOnCPU(bool compute_on_cpu)` | [`simulation/include/pcl/simulation/range_likelihood.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/range_likelihood.h#L175) | — | 仅更新 `compute_likelihood_on_cpu_`，无逐项遍历。 |
| `void pcl::simulation::RangeLikelihood::setSumOnCPU(bool sum_on_cpu)` | [`simulation/include/pcl/simulation/range_likelihood.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/range_likelihood.h#L181) | — | 仅更新 `aggregate_on_cpu_`，无逐项遍历。 |
| `void pcl::simulation::RangeLikelihood::setUseColor(bool use_color)` | [`simulation/include/pcl/simulation/range_likelihood.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/range_likelihood.h#L187) | — | 仅更新 `use_color_`，无逐项遍历。 |
| `float pcl::simulation::RangeLikelihood::getZNear() const` | [`simulation/include/pcl/simulation/range_likelihood.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/range_likelihood.h#L202) | — | 仅返回 `z_near_` 的当前值。 |
| `float pcl::simulation::RangeLikelihood::getZFar() const` | [`simulation/include/pcl/simulation/range_likelihood.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/range_likelihood.h#L208) | — | 仅返回 `z_far_` 的当前值。 |
| `void pcl::simulation::RangeLikelihood::setZNear(float z)` | [`simulation/include/pcl/simulation/range_likelihood.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/range_likelihood.h#L214) | — | 仅更新 `z_near_`，无逐项遍历。 |
| `void pcl::simulation::RangeLikelihood::setZFar(float z)` | [`simulation/include/pcl/simulation/range_likelihood.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/range_likelihood.h#L220) | — | 仅更新 `z_far_`，无逐项遍历。 |
| `template <class T> T pcl::simulation::sqr(T val)` | [`simulation/include/pcl/simulation/range_likelihood.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/range_likelihood.h#L314) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## simulation/src/camera.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `void pcl::simulation::Camera::move(double vx, double vy, double vz)` | [`simulation/src/camera.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/camera.cpp#L6) | — | 本层调用 `pretranslate`，没有独立的批量读写。 |
| `void pcl::simulation::Camera::updatePose()` | [`simulation/src/camera.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/camera.cpp#L17) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::simulation::Camera::setParameters(int width, int height, float fx, float fy, float cx, float cy, float z_near, float z_far)` | [`simulation/src/camera.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/camera.cpp#L32) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::simulation::Camera::initializeCameraParameters()` | [`simulation/src/camera.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/camera.cpp#L60) | — | 本层调用 `setParameters`，没有独立的批量读写。 |

## simulation/src/glsl_shader.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `readTextFile(const char* filename)` | [`simulation/src/glsl_shader.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/glsl_shader.cpp#L15) | — | 围绕 `open` 处理一次调用，未见本层独立批次 |
| `simulation::gllib::Program::Program()` | [`simulation/src/glsl_shader.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/glsl_shader.cpp#L33) | — | 空函数体，仅保留接口或初始化列表 |
| `pcl::simulation::gllib::Program::~Program() = default` | [`simulation/src/glsl_shader.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/glsl_shader.cpp#L35) | — | 显式默认成员，没有自写的批量操作 |
| `simulation::gllib::Program::getUniformLocation(const std::string& name) const` | [`simulation/src/glsl_shader.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/glsl_shader.cpp#L37) | — | 单次读取、判定或单对象运算，批次由上层提供 |
| `simulation::gllib::Program::setUniform(const std::string& name, const Eigen::Vector2f& v) const` | [`simulation/src/glsl_shader.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/glsl_shader.cpp#L43) | — | 配置当前实例或重置其状态，批量处理在使用处 |
| `simulation::gllib::Program::setUniform(const std::string& name, const Eigen::Vector3f& v) const` | [`simulation/src/glsl_shader.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/glsl_shader.cpp#L51) | — | 配置当前实例或重置其状态，批量处理在使用处 |
| `simulation::gllib::Program::setUniform(const std::string& name, const Eigen::Vector4f& v) const` | [`simulation/src/glsl_shader.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/glsl_shader.cpp#L59) | — | 配置当前实例或重置其状态，批量处理在使用处 |
| `simulation::gllib::Program::setUniform(const std::string& name, const Eigen::Matrix3f& v) const` | [`simulation/src/glsl_shader.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/glsl_shader.cpp#L67) | — | 配置当前实例或重置其状态，批量处理在使用处 |
| `simulation::gllib::Program::setUniform(const std::string& name, const Eigen::Matrix4f& v) const` | [`simulation/src/glsl_shader.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/glsl_shader.cpp#L75) | — | 配置当前实例或重置其状态，批量处理在使用处 |
| `simulation::gllib::Program::setUniform(const std::string& name, float v) const` | [`simulation/src/glsl_shader.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/glsl_shader.cpp#L83) | — | 配置当前实例或重置其状态，批量处理在使用处 |
| `simulation::gllib::Program::setUniform(const std::string& name, int v) const` | [`simulation/src/glsl_shader.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/glsl_shader.cpp#L90) | — | 配置当前实例或重置其状态，批量处理在使用处 |
| `simulation::gllib::Program::setUniform(const std::string& name, bool v) const` | [`simulation/src/glsl_shader.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/glsl_shader.cpp#L97) | — | 配置当前实例或重置其状态，批量处理在使用处 |
| `simulation::gllib::Program::addShaderText(const std::string& text, ShaderType shader_type) const` | [`simulation/src/glsl_shader.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/glsl_shader.cpp#L104) | — | 围绕 `glCreateShader` 处理一次调用，未见本层独立批次 |
| `simulation::gllib::Program::addShaderFile(const std::string& filename, ShaderType shader_type) const` | [`simulation/src/glsl_shader.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/glsl_shader.cpp#L128) | — | 围绕 `readTextFile` 处理一次调用，未见本层独立批次 |
| `simulation::gllib::Program::link() const` | [`simulation/src/glsl_shader.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/glsl_shader.cpp#L141) | — | 围绕 `glLinkProgram` 处理一次调用，未见本层独立批次 |
| `simulation::gllib::Program::use() const` | [`simulation/src/glsl_shader.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/glsl_shader.cpp#L150) | — | 围绕 `glUseProgram` 处理一次调用，未见本层独立批次 |
| `simulation::gllib::getGLError()` | [`simulation/src/glsl_shader.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/glsl_shader.cpp#L156) | — | 经图形对象逐项读写，接口有状态，未取得直接可写的成批数组 |
| `simulation::gllib::printShaderInfoLog(GLuint shader)` | [`simulation/src/glsl_shader.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/glsl_shader.cpp#L190) | — | 围绕 `glGetShaderiv` 处理一次调用，未见本层独立批次 |
| `simulation::gllib::printProgramInfoLog(GLuint program)` | [`simulation/src/glsl_shader.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/glsl_shader.cpp#L210) | — | 围绕 `glGetProgramiv` 处理一次调用，未见本层独立批次 |
| `simulation::gllib::Program::loadProgramFromText( const std::string& vertex_shader_text, const std::string& fragment_shader_text)` | [`simulation/src/glsl_shader.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/glsl_shader.cpp#L230) | — | 围绕 `Ptr` 处理一次调用，未见本层独立批次 |
| `simulation::gllib::Program::loadProgramFromFile( const std::string& vertex_shader_file, const std::string& fragment_shader_file)` | [`simulation/src/glsl_shader.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/glsl_shader.cpp#L250) | — | 围绕 `Ptr` 处理一次调用，未见本层独立批次 |

## simulation/src/model.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::simulation::TriangleMeshModel::TriangleMeshModel(pcl::PolygonMesh::Ptr plg)` | [`simulation/src/model.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/model.cpp#L5) | — | 按 `const auto& field : plg->cloud.fields` 调用 `glBindBuffer`，暂未识别出可省去的独立数值操作或数据重排。 |
| `void pcl::simulation::TriangleMeshModel::draw()` | [`simulation/src/model.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/model.cpp#L74) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `pcl::simulation::TriangleMeshModel::~TriangleMeshModel()` | [`simulation/src/model.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/model.cpp#L103) | — | 释放对象资源，未承担逐元素数值变换。 |
| `pcl::simulation::PolygonMeshModel::~PolygonMeshModel()` | [`simulation/src/model.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/model.cpp#L178) | — | 按 `auto& polygon : polygons` 逐项处理，暂未识别出可省去的独立数值操作或数据重排。 |
| `void pcl::simulation::PolygonMeshModel::draw()` | [`simulation/src/model.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/model.cpp#L187) | — | 抽样次序及状态影响下一次选择，未分离出另一个规整扫描。 |
| `pcl::simulation::PointCloudModel::~PointCloudModel()` | [`simulation/src/model.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/model.cpp#L225) | — | 释放对象资源，未承担逐元素数值变换。 |
| `void pcl::simulation::PointCloudModel::draw()` | [`simulation/src/model.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/model.cpp#L231) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `pcl::simulation::Quad::Quad()` | [`simulation/src/model.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/model.cpp#L256) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::simulation::Quad::~Quad()` | [`simulation/src/model.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/model.cpp#L272) | — | 释放对象资源，未承担逐元素数值变换。 |
| `void pcl::simulation::Quad::render() const` | [`simulation/src/model.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/model.cpp#L274) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `pcl::simulation::TexturedQuad::TexturedQuad(int width, int height)` | [`simulation/src/model.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/model.cpp#L291) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::simulation::TexturedQuad::~TexturedQuad()` | [`simulation/src/model.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/model.cpp#L316) | — | 释放对象资源，未承担逐元素数值变换。 |
| `void pcl::simulation::TexturedQuad::setTexture(const std::uint8_t* data) const` | [`simulation/src/model.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/model.cpp#L318) | — | 本层调用 `glBindTexture`，没有独立的批量读写。 |
| `void pcl::simulation::TexturedQuad::render()` | [`simulation/src/model.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/model.cpp#L327) | — | 本层调用 `use`，没有独立的批量读写。 |

## simulation/src/range_likelihood.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `int max_level(int a, int b)` | [`simulation/src/range_likelihood.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/range_likelihood.cpp#L234) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |
| `void display_tic_toc(std::vector<double>& tic_toc, const std::string& fun_name)` | [`simulation/src/range_likelihood.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/range_likelihood.cpp#L250) | — | 按 `i < tic_toc_size` 逐项处理，暂未识别出可省去的独立数值操作或数据重排。 |
| `pcl::simulation::RangeLikelihood::RangeLikelihood( int rows, int cols, int row_height, int col_width, Scene::Ptr scene)` | [`simulation/src/range_likelihood.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/range_likelihood.cpp#L275) | — | 按流或文件接口处理单次输入输出，顺序由格式约定决定。 |
| `pcl::simulation::RangeLikelihood::~RangeLikelihood()` | [`simulation/src/range_likelihood.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/range_likelihood.cpp#L470) | — | 释放对象资源，未承担逐元素数值变换。 |
| `double pcl::simulation::RangeLikelihood::sampleNormal(double sigma)` | [`simulation/src/range_likelihood.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/range_likelihood.cpp#L489) | — | 本层调用 `dist`，没有独立的批量读写。 |
| `void pcl::simulation::RangeLikelihood::setupProjectionMatrix() const` | [`simulation/src/range_likelihood.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/range_likelihood.cpp#L496) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::simulation::RangeLikelihood::applyCameraTransform(const Eigen::Isometry3d& pose)` | [`simulation/src/range_likelihood.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/range_likelihood.cpp#L524) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `void pcl::simulation::RangeLikelihood::drawParticles( std::vector<Eigen::Isometry3d, Eigen::aligned_allocator<Eigen::Isometry3d>> poses)` | [`simulation/src/range_likelihood.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/range_likelihood.cpp#L539) | — | 抽样次序及状态影响下一次选择，未分离出另一个规整扫描。 |
| `float costFunction0(float ref_val, float depth_val)` | [`simulation/src/range_likelihood.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/range_likelihood.cpp#L575) | — | 本层调用 `sqr`，没有独立的批量读写。 |
| `float costFunction1(float ref_val, float depth_val)` | [`simulation/src/range_likelihood.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/range_likelihood.cpp#L587) | — | 本层调用 `sqr`，没有独立的批量读写。 |
| `float costFunction2(float ref_val, float depth_val)` | [`simulation/src/range_likelihood.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/range_likelihood.cpp#L604) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `float costFunction3(float ref_val, float depth_val)` | [`simulation/src/range_likelihood.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/range_likelihood.cpp#L636) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `float costFunction4(float ref_val, float depth_val)` | [`simulation/src/range_likelihood.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/range_likelihood.cpp#L659) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `double costFunction5(double measured_depth, double model_disp, double sigma, double floor_proportion)` | [`simulation/src/range_likelihood.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/range_likelihood.cpp#L701) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::simulation::RangeLikelihood::getRangeImagePlanar(pcl::RangeImagePlanar& rip) const` | [`simulation/src/range_likelihood.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/range_likelihood.cpp#L912) | — | 本层调用 `setDepthImage`，没有独立的批量读写。 |
| `simulation::RangeLikelihood::computeScoresShader(float* reference)` | [`simulation/src/range_likelihood.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/range_likelihood.cpp#L1030) | — | 围绕 `getGLError` 处理一次调用，未见本层独立批次 |
| `void RangeLikelihood::render( const std::vector<Eigen::Isometry3d, Eigen::aligned_allocator<Eigen::Isometry3d>>& poses)` | [`simulation/src/range_likelihood.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/range_likelihood.cpp#L1122) | — | 按流或文件接口处理单次输入输出，顺序由格式约定决定。 |
| `const float* RangeLikelihood::getDepthBuffer() const` | [`simulation/src/range_likelihood.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/range_likelihood.cpp#L1207) | — | 按流或文件接口处理单次输入输出，顺序由格式约定决定。 |
| `const std::uint8_t* RangeLikelihood::getColorBuffer() const` | [`simulation/src/range_likelihood.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/range_likelihood.cpp#L1225) | — | 按流或文件接口处理单次输入输出，顺序由格式约定决定。 |
| `const float* RangeLikelihood::getScoreBuffer() const` | [`simulation/src/range_likelihood.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/range_likelihood.cpp#L1255) | — | 按流或文件接口处理单次输入输出，顺序由格式约定决定。 |

## simulation/src/scene.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `void pcl::simulation::Scene::add(Model::Ptr model)` | [`simulation/src/scene.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/scene.cpp#L13) | — | 本层调用 `push_back`，没有独立的批量读写。 |
| `void pcl::simulation::Scene::addCompleteModel(std::vector<Model::Ptr> model)` | [`simulation/src/scene.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/scene.cpp#L19) | — | 本层调用 `push_back`，没有独立的批量读写。 |
| `void pcl::simulation::Scene::draw()` | [`simulation/src/scene.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/scene.cpp#L25) | — | 抽样次序及状态影响下一次选择，未分离出另一个规整扫描。 |
| `void pcl::simulation::Scene::clear()` | [`simulation/src/scene.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/scene.cpp#L32) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |

## simulation/src/sum_reduce.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `simulation::SumReduce::SumReduce(int width, int height, int levels)` | [`simulation/src/sum_reduce.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/sum_reduce.cpp#L5) | — | 经图形对象逐项读写，接口有状态，未取得直接可写的成批数组 |
| `simulation::SumReduce::~SumReduce()` | [`simulation/src/sum_reduce.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/sum_reduce.cpp#L57) | — | 释放对象拥有的资源，需遵循销毁次序 |
| `simulation::SumReduce::sum(GLuint input_array, float* output_array)` | [`simulation/src/sum_reduce.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/sum_reduce.cpp#L63) | — | 经图形对象逐项读写，接口有状态，未取得直接可写的成批数组 |
