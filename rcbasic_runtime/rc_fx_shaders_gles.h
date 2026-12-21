#ifndef RC_FX_SHADERS_GLES_H_INCLUDED
#define RC_FX_SHADERS_GLES_H_INCLUDED

// GLSL ES 1.00 (GLES2 / WebGL1) versions of the FX material shaders.
// They use the COGLES2 built-in attribute and uniform names:
//   attributes: inVertexPosition, inVertexNormal, inVertexColor,
//               inTexCoord0, inVertexTangent, inVertexBinormal
//   uniforms:   uWVPMatrix, uWVMatrix, uNMatrix, uTMatrix0,
//               uLightPosition (eye space), uLightAmbient, uLightDiffuse,
//               uLightSpecular, uMaterialDiffuse, uMaterialSpecular
// CShader.cpp sets the built-in uniforms when a GLES2/WebGL1 driver is used.

// --------------------------------------------------------------------------
// refraction1
// --------------------------------------------------------------------------

std::string refraction1_vert_es =
"attribute vec3 inVertexPosition; \n"
"attribute vec3 inVertexNormal; \n"
"uniform mat4 uWVPMatrix; \n"
"uniform mat4 uWVMatrix; \n"
"uniform mat4 uNMatrix; \n"
"uniform vec4 uLightPosition; \n"
"varying vec3  Normal; \n"
"varying vec3  EyeDir; \n"
"varying vec4  EyePos; \n"
"varying float LightIntensity; \n"
"void main(void) \n"
"{ \n"
"    vec4 pos = uWVMatrix * vec4(inVertexPosition, 1.0); \n"
"    gl_Position    = uWVPMatrix * vec4(inVertexPosition, 1.0); \n"
"    Normal         = normalize((uNMatrix * vec4(inVertexNormal, 0.0)).xyz); \n"
"    EyeDir         = pos.xyz; \n"
"    EyePos         = gl_Position; \n"
"    LightIntensity = max(dot(normalize(uLightPosition.xyz - EyeDir), Normal), 0.0); \n"
"}";

std::string refraction1_frag_es =
"precision mediump float; \n"
"const vec3 Xunitvec = vec3 (1.0, 0.0, 0.0); \n"
"const vec3 Yunitvec = vec3 (0.0, 1.0, 0.0); \n"
"uniform vec3  BaseColor; \n"
"uniform float Depth; \n"
"uniform float MixRatio; \n"
"uniform float FrameWidth; \n"
"uniform float FrameHeight; \n"
"uniform sampler2D EnvMap; \n"
"uniform sampler2D RefractionMap; \n"
"varying vec3  Normal; \n"
"varying vec3  EyeDir; \n"
"varying vec4  EyePos; \n"
"varying float LightIntensity; \n"
"void main (void) \n"
"{ \n"
"    vec3 reflectDir = reflect(EyeDir, Normal); \n"
"    vec2 index; \n"
"    index.y = dot(normalize(reflectDir), Yunitvec); \n"
"    reflectDir.y = 0.0; \n"
"    index.x = dot(normalize(reflectDir), Xunitvec) * 0.5; \n"
"    if (reflectDir.z >= 0.0) \n"
"        index = (index + 1.0) * 0.5; \n"
"    else \n"
"    { \n"
"        index.y = (index.y + 1.0) * 0.5; \n"
"        index.x = (-index.x) * 0.5 + 1.0; \n"
"    } \n"
"    vec3 envColor = vec3 (texture2D(EnvMap, index)); \n"
"    float fresnel = abs(dot(normalize(EyeDir), Normal)); \n"
"    fresnel *= MixRatio; \n"
"    fresnel = clamp(fresnel, 0.1, 0.9); \n"
"    vec3 refractionDir = normalize(EyeDir) - normalize(Normal); \n"
"    float depthVal = Depth / -refractionDir.z; \n"
"    float recipW = 1.0 / EyePos.w; \n"
"    vec2 eye = EyePos.xy * vec2(recipW); \n"
"    index.x = (eye.x + refractionDir.x * depthVal); \n"
"    index.y = (eye.y + refractionDir.y * depthVal); \n"
"    index.x = index.x / 2.0 + 0.5; \n"
"    index.y = index.y / 2.0 + 0.5; \n"
"    float recip1k = 1.0 / 255.0; \n"
"    index.x = clamp(index.x, 0.0, 1.0 - recip1k); \n"
"    index.y = clamp(index.y, 0.0, 1.0 - recip1k); \n"
"    index.x = index.x * FrameWidth * recip1k; \n"
"    index.y = index.y * FrameHeight * recip1k; \n"
"    vec3 RefractionColor = vec3 (texture2D(RefractionMap, index)); \n"
"    vec3 base = LightIntensity * BaseColor; \n"
"    envColor = mix(envColor, RefractionColor, fresnel); \n"
"    envColor = mix(envColor, base, 0.2); \n"
"    gl_FragColor = vec4 (envColor, 1.0); \n"
"}";

// --------------------------------------------------------------------------
// refraction2
// --------------------------------------------------------------------------

std::string refraction2_vert_es =
"attribute vec3 inVertexPosition; \n"
"attribute vec3 inVertexNormal; \n"
"attribute vec4 inVertexColor; \n"
"uniform mat4 uWVPMatrix; \n"
"uniform mat4 uNMatrix; \n"
"uniform vec4 uLightPosition; \n"
"varying vec3 vertex_light_position; \n"
"varying vec3 vertex_normal; \n"
"varying vec4 vColor; \n"
"void main() { \n"
"   vertex_normal = normalize((uNMatrix * vec4(inVertexNormal, 0.0)).xyz); \n"
"   vertex_light_position = normalize(uLightPosition.xyz); \n"
"   vColor = inVertexColor.bgra; \n"
"   gl_Position = uWVPMatrix * vec4(inVertexPosition, 1.0); \n"
"}";

std::string refraction2_frag_es =
"precision mediump float; \n"
"varying vec3 vertex_light_position; \n"
"varying vec3 vertex_normal; \n"
"varying vec4 vColor; \n"
"void main() { \n"
"   float diffuse_value = max(dot(vertex_normal, vertex_light_position), 0.0); \n"
"   gl_FragColor = vColor * diffuse_value; \n"
"}";

// --------------------------------------------------------------------------
// gooch
// --------------------------------------------------------------------------

std::string gooch_vert_es =
"attribute vec3 inVertexPosition; \n"
"attribute vec3 inVertexNormal; \n"
"uniform mat4 uWVPMatrix; \n"
"uniform mat4 uWVMatrix; \n"
"uniform mat4 uNMatrix; \n"
"uniform vec4 uLightPosition; \n"
"varying float NdotL; \n"
"varying vec3  ReflectVec; \n"
"varying vec3  ViewVec; \n"
"void main(void) \n"
"{ \n"
"    vec3 ecPos      = (uWVMatrix * vec4(inVertexPosition, 1.0)).xyz; \n"
"    vec3 tnorm      = normalize((uNMatrix * vec4(inVertexNormal, 0.0)).xyz); \n"
"    vec3 lightVec   = normalize(uLightPosition.xyz - ecPos); \n"
"    ReflectVec      = normalize(reflect(-lightVec, tnorm)); \n"
"    ViewVec         = normalize(-ecPos); \n"
"    NdotL           = (dot(lightVec, tnorm) + 1.0) * 0.5; \n"
"    gl_Position     = uWVPMatrix * vec4(inVertexPosition, 1.0); \n"
"}";

std::string gooch_frag_es =
"precision mediump float; \n"
"uniform vec3  SurfaceColor; \n"
"uniform vec3  WarmColor; \n"
"uniform vec3  CoolColor; \n"
"uniform float DiffuseWarm; \n"
"uniform float DiffuseCool; \n"
"varying float NdotL; \n"
"varying vec3  ReflectVec; \n"
"varying vec3  ViewVec; \n"
"void main (void) \n"
"{ \n"
"    vec3 kcool    = min(CoolColor + DiffuseCool * SurfaceColor, 1.0); \n"
"    vec3 kwarm    = min(WarmColor + DiffuseWarm * SurfaceColor, 1.0); \n"
"    vec3 kfinal   = mix(kcool, kwarm, NdotL); \n"
"    vec3 nreflect = normalize(ReflectVec); \n"
"    vec3 nview    = normalize(ViewVec); \n"
"    float spec    = max(dot(nreflect, nview), 0.0); \n"
"    spec          = pow(spec, 32.0); \n"
"    gl_FragColor = vec4 (min(kfinal + spec, 1.0), 1.0); \n"
"}";

// --------------------------------------------------------------------------
// style
// --------------------------------------------------------------------------

std::string style_vert_es =
"attribute vec3 inVertexPosition; \n"
"attribute vec3 inVertexNormal; \n"
"attribute vec2 inTexCoord0; \n"
"uniform mat4 uWVPMatrix; \n"
"uniform mat4 uTMatrix0; \n"
"varying vec3 normalVec; \n"
"varying vec3 vertVec; \n"
"varying vec2 vTexCoord; \n"
"void main() \n"
"{ \n"
"    vertVec = inVertexPosition.xyz; \n"
"    normalVec = inVertexNormal; \n"
"    vTexCoord = (uTMatrix0 * vec4(inTexCoord0.x, inTexCoord0.y, 1.0, 1.0)).xy; \n"
"    gl_Position = uWVPMatrix * vec4(inVertexPosition, 1.0); \n"
"}";

std::string style_frag_es =
"precision mediump float; \n"
"uniform sampler2D tex; \n"
"uniform vec3 lightPos; \n"
"varying vec3 normalVec; \n"
"varying vec3 vertVec; \n"
"varying vec2 vTexCoord; \n"
"void main() \n"
"{ \n"
"   vec4 colorTex = texture2D(tex, vTexCoord); \n"
"   vec3 eyePos = lightPos; \n"
"   eyePos.y += 1.0; \n"
"   vec3 eyeVec = normalize(eyePos - vertVec); \n"
"   vec3 lightVec = normalize(lightPos - vertVec); \n"
"   vec4 black = vec4(0.0, 0.0, 0.0, 1.0); \n"
"   float s = max(dot(normalVec, eyeVec), 0.0); \n"
"   float diffuse = max(dot(normalVec, lightVec), 0.0); \n"
"   gl_FragColor = (colorTex) * 1.4; \n"
"   if (s < 0.25) { \n"
"       gl_FragColor = black; \n"
"   } else { \n"
"       if (diffuse < 0.5) { \n"
"           gl_FragColor *= 0.4; \n"
"       } \n"
"       if (s < 0.9) { \n"
"           gl_FragColor *= 0.8; \n"
"       } else { \n"
"           gl_FragColor *= 1.4; \n"
"       } \n"
"   } \n"
"}";

// --------------------------------------------------------------------------
// glass (FX_MATERIAL_TYPE_NORMAL_BLEND)
// --------------------------------------------------------------------------

std::string glass_vert_es =
"attribute vec3 inVertexPosition; \n"
"attribute vec3 inVertexNormal; \n"
"uniform mat4 uWVPMatrix; \n"
"uniform mat4 uWVMatrix; \n"
"uniform mat4 uNMatrix; \n"
"varying vec3 fvNormal; \n"
"varying vec3 fvViewVec; \n"
"void main( void ) \n"
"{ \n"
"    float dist = 0.00087; \n"
"    gl_Position = uWVPMatrix * vec4(inVertexPosition, 1.0); \n"
"    fvNormal    = (uNMatrix * vec4(inVertexNormal, 0.0)).xyz; \n"
"    fvViewVec   = dist * (uWVMatrix * vec4(inVertexPosition, 1.0)).xyz; \n"
"}";

std::string glass_frag_es =
"precision mediump float; \n"
"uniform float Alpha; \n"
"varying vec3 fvNormal; \n"
"varying vec3 fvViewVec; \n"
"void main( void ) \n"
"{ \n"
"  vec4 color; \n"
"  vec4 temp; \n"
"  temp.xyz = -normalize(fvNormal); \n"
"  color.r = temp.r + 0.5; \n"
"  color.g = temp.g + 0.5; \n"
"  color.b = temp.b + 0.5; \n"
"  color.a = Alpha; \n"
"  float t = (1.0 - fvViewVec.z) / 2.0; \n"
"  if (t < 0.0) { t = 0.0; } \n"
"  gl_FragColor = color; \n"
"}";

// --------------------------------------------------------------------------
// outline
// --------------------------------------------------------------------------

std::string outline_vert_es =
"attribute vec3 inVertexPosition; \n"
"varying vec2 vsUV; \n"
"void main() \n"
"{ \n"
"   gl_Position = vec4(inVertexPosition, 1.0); \n"
"   vsUV        = (inVertexPosition.xy * 0.5) + 0.5; \n"
"}";

std::string outline_frag_es =
"precision mediump float; \n"
"varying vec2 vsUV; \n"
"uniform vec2 viewportSize; \n"
"#define LINE_WEIGHT 4.0 \n"
"uniform sampler2D gbufferNormals; \n"
"uniform sampler2D gbufferAlbedo; \n"
"uniform sampler2D gbufferMask; \n"
"void main() \n"
"{ \n"
"   float dx = (1.0 / viewportSize.x) * LINE_WEIGHT; \n"
"   float dy = (1.0 / viewportSize.y) * LINE_WEIGHT; \n"
"   vec2 uvCenter   = vsUV; \n"
"   vec2 uvRight    = vec2(uvCenter.x + dx, uvCenter.y); \n"
"   vec2 uvTop      = vec2(uvCenter.x,      uvCenter.y - dx); \n"
"   vec2 uvTopRight = vec2(uvCenter.x + dx, uvCenter.y - dx); \n"
"   vec3 mCenter   = texture2D(gbufferNormals, uvCenter).rgb; \n"
"   vec3 mTop      = texture2D(gbufferNormals, uvTop).rgb; \n"
"   vec3 mRight    = texture2D(gbufferNormals, uvRight).rgb; \n"
"   vec3 mTopRight = texture2D(gbufferNormals, uvTopRight).rgb; \n"
"   vec3 dT  = abs(mCenter - mTop); \n"
"   vec3 dR  = abs(mCenter - mRight); \n"
"   vec3 dTR = abs(mCenter - mTopRight); \n"
"   float dTmax  = max(dT.x, max(dT.y, dT.z)); \n"
"   float dRmax  = max(dR.x, max(dR.y, dR.z)); \n"
"   float dTRmax = max(dTR.x, max(dTR.y, dTR.z)); \n"
"   float deltaRaw = 0.0; \n"
"   deltaRaw = max(deltaRaw, dTmax); \n"
"   deltaRaw = max(deltaRaw, dRmax); \n"
"   deltaRaw = max(deltaRaw, dTRmax); \n"
"   float threshold    = 0.8; \n"
"   float deltaClipped = clamp((deltaRaw * 2.0) - threshold, 0.0, 1.0); \n"
"   float oI = deltaClipped; \n"
"   vec4 outline = vec4(oI, oI, oI, 1.0); \n"
"   vec4 albedo  = texture2D(gbufferAlbedo, vsUV); \n"
"   gl_FragColor = albedo - outline; \n"
"}";

// --------------------------------------------------------------------------
// plastic
// --------------------------------------------------------------------------

std::string plastic_vert_es =
"attribute vec3 inVertexPosition; \n"
"attribute vec3 inVertexNormal; \n"
"uniform mat4 uWVPMatrix; \n"
"uniform mat4 uWVMatrix; \n"
"uniform mat4 uNMatrix; \n"
"uniform vec4 uLightPosition; \n"
"varying vec3 tnorm; \n"
"varying vec3 lightVec; \n"
"void main(void) \n"
"{ \n"
"   vec3 ecPosition = (uWVMatrix * vec4(inVertexPosition, 1.0)).xyz; \n"
"   tnorm = normalize((uNMatrix * vec4(inVertexNormal, 0.0)).xyz); \n"
"   lightVec = normalize((uWVMatrix * uLightPosition).xyz - ecPosition); \n"
"   gl_Position = uWVPMatrix * vec4(inVertexPosition, 1.0); \n"
"}";

std::string plastic_frag_es =
"precision mediump float; \n"
"uniform vec4 Color; \n"
"uniform float intensity; \n"
"varying vec3 tnorm; \n"
"varying vec3 lightVec; \n"
"void main(void) \n"
"{ \n"
"   float v = 0.5 * (1.0 + dot(normalize(lightVec), tnorm)); \n"
"   v = pow(v, intensity); \n"
"   gl_FragColor = v * Color; \n"
"}";

// --------------------------------------------------------------------------
// tangent
// --------------------------------------------------------------------------

std::string tangent_vert_es =
"uniform mat4 uWVPMatrix; \n"
"uniform mat4 uTMatrix0; \n"
"uniform mat4 matView; \n"
"uniform float bViewSpace; \n"
"attribute vec3 inVertexPosition; \n"
"attribute vec3 inVertexNormal; \n"
"attribute vec2 inTexCoord0; \n"
"attribute vec3 inVertexTangent; \n"
"attribute vec3 inVertexBinormal; \n"
"varying vec2 TexCoord; \n"
"varying vec3 Normal; \n"
"varying vec3 Binormal; \n"
"varying vec3 Tangent; \n"
"void main( void ) \n"
"{ \n"
"   mat4 matTransform = mat4( 1.0, 0.0, 0.0, 0.0, \n"
"                             0.0, 1.0, 0.0, 0.0, \n"
"                             0.0, 0.0, 1.0, 0.0, \n"
"                             0.0, 0.0, 0.0, 1.0 ); \n"
"   vec3 rm_Tangent = inVertexTangent; \n"
"   vec3 rm_Binormal = -inVertexBinormal; \n"
"   if( bViewSpace != 0.0 ) \n"
"   { \n"
"      matTransform = matView; \n"
"   } \n"
"   gl_Position = uWVPMatrix * vec4(inVertexPosition, 1.0); \n"
"   TexCoord    = (uTMatrix0 * vec4(inTexCoord0.x, inTexCoord0.y, 1.0, 1.0)).xy; \n"
"   Normal      = ( ( matTransform * vec4( inVertexNormal.xyz, 1.0 ) ).xyz + 1.0 ) / 2.0; \n"
"   Binormal    = ( ( matTransform * vec4( rm_Binormal.xyz, 1.0 ) ).xyz + 1.0 ) / 2.0; \n"
"   Tangent     = ( ( matTransform * vec4( rm_Tangent.xyz, 1.0 ) ).xyz + 1.0 ) / 2.0; \n"
"}";

std::string tangent_frag_es =
"precision mediump float; \n"
"varying vec2 TexCoord; \n"
"varying vec3 Normal; \n"
"varying vec3 Binormal; \n"
"varying vec3 Tangent; \n"
"void main( void ) \n"
"{ \n"
"   vec4 color = vec4( 0.0, 0.0, 0.0, 1.0 ); \n"
"   color.xyz = Tangent; \n"
"   gl_FragColor = color; \n"
"}";

// --------------------------------------------------------------------------
// speaker
// --------------------------------------------------------------------------

std::string speaker_vert_es =
"uniform mat4 uWVPMatrix; \n"
"uniform mat4 uWVMatrix; \n"
"uniform mat4 uNMatrix; \n"
"uniform mat4 uTMatrix0; \n"
"uniform vec4 uLightPosition; \n"
"uniform mat4 view_proj_matrix; \n"
"uniform mat4 view_matrix; \n"
"uniform float time_0_X; \n"
"uniform float pulseSharpness; \n"
"uniform float bassFrequency; \n"
"uniform float amplitude; \n"
"uniform float beat; \n"
"attribute vec3 inVertexPosition; \n"
"attribute vec2 inTexCoord0; \n"
"varying vec2 vTexCoord; \n"
"varying vec3 vNormalES; \n"
"varying vec3 vViewVec; \n"
"varying vec3 vLightDir; \n"
"const vec2 offY = vec2(0.0, 0.1); \n"
"const vec2 offZ = vec2(0.1, 0.0); \n"
"const float PI2 = 6.2831853; \n"
"float getX(vec2 pos, float pulse) \n"
"{ \n"
"   float d = length(pos); \n"
"   float x = 15.0 * smoothstep(20.0, 25.0, d) \n"
"           - 0.4 * smoothstep(30.0, 62.0, d) * d; \n"
"   return x + pulse * sqrt(80.0 - d); \n"
"} \n"
"void main(void) \n"
"{ \n"
"   vec4 Pos = vec4(inVertexPosition, 1.0); \n"
"   float t = fract(beat * time_0_X); \n"
"   float invMax = (pulseSharpness + 1.0) * pow(1.0 + 1.0 / pulseSharpness, pulseSharpness); \n"
"   float pulse = amplitude * invMax * t * pow(1.0 - t, pulseSharpness); \n"
"   pulse *= sin(bassFrequency * PI2 * time_0_X); \n"
"   float x0 = getX(Pos.yz, pulse); \n"
"   float d = length(Pos.yz + offY); \n"
"   float x = 15.0 * smoothstep(20.0, 25.0, d) - 0.4 * smoothstep(30.0, 62.0, d) * d; \n"
"   float x1 = x + pulse * sqrt(80.0 - d); \n"
"   d = length(Pos.yz + offZ); \n"
"   x = 15.0 * smoothstep(20.0, 25.0, d) - 0.4 * smoothstep(30.0, 62.0, d) * d; \n"
"   float x2 = x + pulse * sqrt(80.0 - d); \n"
"   vec3 tangent  = vec3(x1 - x0, offY); \n"
"   vec3 binormal = vec3(x2 - x0, offZ); \n"
"   vec3 normal = normalize(cross(tangent, binormal)); \n"
"   gl_Position = uWVPMatrix * Pos; \n"
"   vTexCoord = 1.0 - inTexCoord0.yx; \n"
"   vNormalES = (uNMatrix * vec4(normal, 0.0)).xyz; \n"
"   vViewVec  = -(uWVMatrix * Pos).xyz; \n"
"   vLightDir = (uWVMatrix * uLightPosition).xyz; \n"
"}";

std::string speaker_frag_es =
"precision mediump float; \n"
"uniform sampler2D Base; \n"
"varying vec2 vTexCoord; \n"
"varying vec3 vNormalES; \n"
"varying vec3 vViewVec; \n"
"varying vec3 vLightDir; \n"
"void main(void) \n"
"{ \n"
"   vec4 base = texture2D(Base, vTexCoord); \n"
"   base = sqrt(base); \n"
"   vec2 l = vTexCoord - 0.5; \n"
"   float gloss = clamp(1.0 - 6.0 * dot(l, l), 0.0, 1.0); \n"
"   vec3 normal = normalize(vNormalES); \n"
"   vec3 lightDir = normalize(vLightDir); \n"
"   float diffuse = 0.5 + 0.5 * dot(lightDir, normal); \n"
"   float specular = pow(clamp(dot(reflect(-normalize(vViewVec), normal), lightDir.xyz), 0.0, 1.0), 64.0); \n"
"   gl_FragColor = 0.8 * diffuse * base + gloss * specular; \n"
"}";

// --------------------------------------------------------------------------
// tx_phong (FX_MATERIAL_TYPE_PHONG_TEXTURE)
// --------------------------------------------------------------------------

std::string tx_phong_vert_es =
"uniform mat4 uWVPMatrix; \n"
"uniform mat4 uWVMatrix; \n"
"uniform mat4 uNMatrix; \n"
"uniform mat4 uTMatrix0; \n"
"uniform vec4 uLightPosition; \n"
"uniform vec3 fvEyePosition; \n"
"attribute vec3 inVertexPosition; \n"
"attribute vec3 inVertexNormal; \n"
"attribute vec2 inTexCoord0; \n"
"varying vec2 Texcoord; \n"
"varying vec3 ViewDirection; \n"
"varying vec3 LightDirection; \n"
"varying vec3 Normal; \n"
"void main( void ) \n"
"{ \n"
"   gl_Position = uWVPMatrix * vec4(inVertexPosition, 1.0); \n"
"   Texcoord    = (uTMatrix0 * vec4(inTexCoord0.x, inTexCoord0.y, 1.0, 1.0)).xy; \n"
"   vec4 fvObjectPosition = uWVMatrix * vec4(inVertexPosition, 1.0); \n"
"   ViewDirection  = fvEyePosition - fvObjectPosition.xyz; \n"
"   LightDirection = uLightPosition.xyz - fvObjectPosition.xyz; \n"
"   Normal         = (uNMatrix * vec4(inVertexNormal, 0.0)).xyz; \n"
"}";

std::string tx_phong_frag_es =
"precision mediump float; \n"
"uniform vec4 fvAmbient; \n"
"uniform vec4 fvSpecular; \n"
"uniform vec4 fvDiffuse; \n"
"uniform float fSpecularPower; \n"
"uniform sampler2D baseMap; \n"
"uniform vec4 uLightAmbient; \n"
"uniform vec4 uLightDiffuse; \n"
"uniform vec4 uLightSpecular; \n"
"varying vec2 Texcoord; \n"
"varying vec3 ViewDirection; \n"
"varying vec3 LightDirection; \n"
"varying vec3 Normal; \n"
"void main( void ) \n"
"{ \n"
"   vec3  fvLightDirection = normalize( LightDirection ); \n"
"   vec3  fvNormal         = normalize( Normal ); \n"
"   float fNDotL           = dot( fvNormal, fvLightDirection ); \n"
"   vec3  fvReflection     = normalize( ( ( 2.0 * fvNormal ) * fNDotL ) - fvLightDirection ); \n"
"   vec3  fvViewDirection  = normalize( ViewDirection ); \n"
"   float fRDotV           = max( 0.0, dot( fvReflection, fvViewDirection ) ); \n"
"   vec4  fvBaseColor      = texture2D( baseMap, Texcoord ); \n"
"   vec4  fvTotalAmbient   = uLightAmbient * fvBaseColor; \n"
"   vec4  fvTotalDiffuse   = uLightDiffuse * fNDotL * fvBaseColor; \n"
"   vec4  fvTotalSpecular  = uLightSpecular * ( pow( fRDotV, fSpecularPower ) ); \n"
"   gl_FragColor = ( fvTotalAmbient + fvTotalDiffuse + fvTotalSpecular ); \n"
"}";

// --------------------------------------------------------------------------
// style2
// --------------------------------------------------------------------------

std::string style2_vert_es =
"attribute vec3 inVertexPosition; \n"
"attribute vec3 inVertexNormal; \n"
"attribute vec2 inTexCoord0; \n"
"uniform mat4 uWVPMatrix; \n"
"uniform mat4 uNMatrix; \n"
"uniform mat4 uTMatrix0; \n"
"varying vec3 normal; \n"
"varying vec2 Texcoord; \n"
"void main() \n"
"{ \n"
"   Texcoord = (uTMatrix0 * vec4(inTexCoord0.x, inTexCoord0.y, 1.0, 1.0)).xy; \n"
"   normal = (uNMatrix * vec4(inVertexNormal, 0.0)).xyz; \n"
"   gl_Position = uWVPMatrix * vec4(inVertexPosition, 1.0); \n"
"}";

std::string style2_frag_es =
"precision mediump float; \n"
"uniform sampler2D baseMap; \n"
"uniform vec4 uLightPosition; \n"
"varying vec3 normal; \n"
"varying vec2 Texcoord; \n"
"void main() \n"
"{ \n"
"   vec4  fvBaseColor = texture2D( baseMap, Texcoord ); \n"
"   float intensity; \n"
"   vec4 color; \n"
"   vec3 n = normalize(normal); \n"
"   intensity = dot(vec3(uLightPosition.xyz), n); \n"
"   if (intensity > 0.95) \n"
"       color = vec4(1.0, 0.5, 0.5, 1.0); \n"
"   else if (intensity > 0.5) \n"
"       color = vec4(0.6, 0.3, 0.3, 1.0); \n"
"   else if (intensity > 0.25) \n"
"       color = vec4(0.4, 0.2, 0.2, 1.0); \n"
"   else \n"
"       color = vec4(0.2, 0.1, 0.1, 1.0); \n"
"   color = color * fvBaseColor; \n"
"   color = normalize(color); \n"
"   gl_FragColor = color; \n"
"}";

// --------------------------------------------------------------------------
// style3
// --------------------------------------------------------------------------

std::string style3_vert_es =
"attribute vec3 inVertexPosition; \n"
"attribute vec3 inVertexNormal; \n"
"uniform mat4 uWVPMatrix; \n"
"uniform mat4 uNMatrix; \n"
"varying vec3 normal; \n"
"void main() \n"
"{ \n"
"   normal = (uNMatrix * vec4(inVertexNormal, 0.0)).xyz; \n"
"   gl_Position = uWVPMatrix * vec4(inVertexPosition, 1.0); \n"
"}";

std::string style3_frag_es =
"precision mediump float; \n"
"uniform vec4 uLightPosition; \n"
"varying vec3 normal; \n"
"void main() \n"
"{ \n"
"   float intensity; \n"
"   vec4 color; \n"
"   vec3 n = normalize(normal); \n"
"   intensity = dot(vec3(uLightPosition.xyz), n); \n"
"   if (intensity > 0.95) \n"
"       color = vec4(1.0, 0.5, 0.5, 1.0); \n"
"   else if (intensity > 0.5) \n"
"       color = vec4(0.6, 0.3, 0.3, 1.0); \n"
"   else if (intensity > 0.25) \n"
"       color = vec4(0.4, 0.2, 0.2, 1.0); \n"
"   else \n"
"       color = vec4(0.2, 0.1, 0.1, 1.0); \n"
"   gl_FragColor = color; \n"
"}";

// --------------------------------------------------------------------------
// style4
// --------------------------------------------------------------------------

std::string style4_vert_es =
"attribute vec3 inVertexPosition; \n"
"attribute vec3 inVertexNormal; \n"
"attribute vec2 inTexCoord0; \n"
"uniform mat4 uWVPMatrix; \n"
"uniform mat4 uWVMatrix; \n"
"uniform mat4 uNMatrix; \n"
"uniform mat4 uTMatrix0; \n"
"varying vec3 vNormal; \n"
"varying vec3 vVertex; \n"
"varying vec2 vTexCoord; \n"
"void main(void) \n"
"{ \n"
"   gl_Position = uWVPMatrix * vec4(inVertexPosition, 1.0); \n"
"   vTexCoord = (uTMatrix0 * vec4(inTexCoord0.x, inTexCoord0.y, 1.0, 1.0)).xy; \n"
"   vVertex = (uWVMatrix * vec4(inVertexPosition, 1.0)).xyz; \n"
"   vNormal = normalize((uNMatrix * vec4(inVertexNormal, 0.0)).xyz); \n"
"}";

std::string style4_frag_es =
"precision mediump float; \n"
"varying vec3 vNormal; \n"
"varying vec3 vVertex; \n"
"varying vec2 vTexCoord; \n"
"uniform float silhouetteThreshold; \n"
"uniform vec4 silhouetteColor; \n"
"uniform float enableLighting; \n"
"uniform sampler2D tex; \n"
"uniform vec4 uMaterialDiffuse; \n"
"uniform vec4 uMaterialSpecular; \n"
"uniform vec4 uLightPosition; \n"
"void main (void) \n"
"{ \n"
"   vec4 materialColor = uMaterialDiffuse; \n"
"   vec4 specularColor = uMaterialSpecular; \n"
"   if(enableLighting == 0.0) \n"
"       specularColor = vec4(1.0, 1.0, 1.0, 1.0); \n"
"   vec3 eyePos = normalize(-vVertex); \n"
"   vec3 lightPos = uLightPosition.xyz; \n"
"   vec3 Normal = vNormal; \n"
"   vec3 EyeVert = normalize(eyePos - vVertex); \n"
"   vec3 LightVert = normalize(lightPos - vVertex); \n"
"   vec3 EyeLight = normalize(LightVert + EyeVert); \n"
"   vec4 texture = texture2D(tex, vTexCoord); \n"
"   float sil = max(dot(Normal, EyeVert), 0.0); \n"
"   if( sil < silhouetteThreshold ) \n"
"       gl_FragColor = silhouetteColor; \n"
"   else \n"
"   { \n"
"       gl_FragColor = materialColor * texture; \n"
"       float spec = pow(max(dot(Normal, EyeLight), 0.0), 5.0); \n"
"       if( spec < 0.05 ) \n"
"           gl_FragColor *= 0.9; \n"
"       else \n"
"           gl_FragColor = specularColor * texture; \n"
"       float diffuse = max(dot(Normal, LightVert), 0.0); \n"
"       if( diffuse < 0.3 && enableLighting != 0.0 ) \n"
"           gl_FragColor *= 0.8; \n"
"   } \n"
"}";

#endif // RC_FX_SHADERS_GLES_H_INCLUDED
