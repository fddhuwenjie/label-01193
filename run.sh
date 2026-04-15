#!/bin/bash

# 等价关系计算程序 - 一键运行脚本
# 兼容 macOS / Linux / Windows (Git Bash/MSYS2/WSL)

RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m'

log_info()  { echo -e "${GREEN}[INFO]${NC} $1"; }
log_warn()  { echo -e "${YELLOW}[WARN]${NC} $1"; }
log_error() { echo -e "${RED}[ERROR]${NC} $1"; }

# 检测操作系统
detect_os() {
    case "$(uname -s)" in
        Darwin*)  OS="mac" ;;
        Linux*)   OS="linux" ;;
        MINGW*|MSYS*|CYGWIN*) OS="windows" ;;
        *)        OS="unknown" ;;
    esac
    log_info "检测到操作系统: $OS"
}

# 检查命令是否存在
command_exists() {
    command -v "$1" >/dev/null 2>&1
}

# 检查 Homebrew 是否存在 (macOS)，不自动安装以避免在受限环境中失败
check_homebrew() {
    if ! command_exists brew; then
        log_error "未检测到 Homebrew，请先手动安装: https://brew.sh"
        log_error "安装完成后重新运行本脚本，或使用 --no-install 跳过自动依赖安装"
        return 1
    fi
}

# 安装 CMake
install_cmake() {
    if command_exists cmake; then
        log_info "CMake 已安装: $(cmake --version | head -n1)"
        return 0
    fi
    
    log_warn "未检测到 CMake，尝试自动安装..."
    case "$OS" in
        mac)
            if check_homebrew && brew install cmake; then
                log_info "CMake 安装成功"
            else
                log_error "CMake 安装失败，请手动安装后重新运行: https://cmake.org/download/"
                return 1
            fi
            ;;
        linux)
            if command_exists apt-get; then
                sudo apt-get update && sudo apt-get install -y cmake \
                    || { log_error "CMake 安装失败，请手动安装: sudo apt-get install cmake"; return 1; }
            elif command_exists yum; then
                sudo yum install -y cmake \
                    || { log_error "CMake 安装失败，请手动安装: sudo yum install cmake"; return 1; }
            elif command_exists pacman; then
                sudo pacman -S --noconfirm cmake \
                    || { log_error "CMake 安装失败，请手动安装: sudo pacman -S cmake"; return 1; }
            else
                log_error "未找到包管理器，请手动安装 CMake: https://cmake.org/download/"
                return 1
            fi
            ;;
        windows)
            if command_exists choco; then
                choco install cmake -y \
                    || { log_error "CMake 安装失败，请从 https://cmake.org/download/ 手动安装"; return 1; }
            elif command_exists pacman; then
                pacman -S --noconfirm mingw-w64-x86_64-cmake \
                    || { log_error "CMake 安装失败，请手动安装"; return 1; }
            else
                log_error "请安装 Chocolatey 或使用 MSYS2，或从 https://cmake.org/download/ 手动安装 CMake"
                return 1
            fi
            ;;
    esac
}

# 安装 C++ 编译器
install_compiler() {
    if command_exists g++ || command_exists clang++; then
        log_info "C++ 编译器已安装"
        return 0
    fi
    
    log_warn "未检测到 C++ 编译器，尝试自动安装..."
    case "$OS" in
        mac)
            if xcode-select --install 2>/dev/null; then
                log_info "Xcode 命令行工具安装请求已发送，安装完成后重新运行本脚本"
                return 1
            else
                log_warn "Xcode 命令行工具已在安装或已存在，继续..."
            fi
            ;;
        linux)
            if command_exists apt-get; then
                sudo apt-get update && sudo apt-get install -y build-essential \
                    || { log_error "编译器安装失败，请手动安装: sudo apt-get install build-essential"; return 1; }
            elif command_exists yum; then
                sudo yum groupinstall -y "Development Tools" \
                    || { log_error "编译器安装失败，请手动安装: sudo yum groupinstall 'Development Tools'"; return 1; }
            elif command_exists pacman; then
                sudo pacman -S --noconfirm base-devel \
                    || { log_error "编译器安装失败，请手动安装: sudo pacman -S base-devel"; return 1; }
            else
                log_error "未找到包管理器，请手动安装 g++ 或 clang++"
                return 1
            fi
            ;;
        windows)
            if command_exists pacman; then
                pacman -S --noconfirm mingw-w64-x86_64-gcc \
                    || { log_error "编译器安装失败，请手动安装 MinGW-w64"; return 1; }
            else
                log_error "请安装 MSYS2 并配置 MinGW-w64，参考: https://www.msys2.org/"
                return 1
            fi
            ;;
    esac
}

# 安装 Make
install_make() {
    if command_exists make; then
        log_info "Make 已安装"
        return 0
    fi
    
    log_warn "未检测到 Make，尝试自动安装..."
    case "$OS" in
        mac)
            if check_homebrew && brew install make; then
                log_info "Make 安装成功"
            else
                log_warn "Make 安装失败，将尝试使用 cmake --build 作为替代"
            fi
            ;;
        linux)
            if command_exists apt-get; then
                sudo apt-get install -y make \
                    || log_warn "Make 安装失败，将尝试使用 cmake --build 作为替代"
            elif command_exists yum; then
                sudo yum install -y make \
                    || log_warn "Make 安装失败，将尝试使用 cmake --build 作为替代"
            else
                log_warn "未找到包管理器安装 Make，将尝试使用 cmake --build 作为替代"
            fi
            ;;
        windows)
            if command_exists pacman; then
                pacman -S --noconfirm make \
                    || log_warn "Make 安装失败，将尝试使用 cmake --build 作为替代"
            else
                log_warn "未能安装 Make，将尝试使用 cmake --build 作为替代"
            fi
            ;;
    esac
}

# 构建项目
build_project() {
    log_info "开始构建项目..."
    
    cd Backend
    
    # 清理旧构建
    rm -rf build 2>/dev/null || true
    mkdir -p build
    cd build
    
    # CMake 配置
    if [ "$OS" = "windows" ]; then
        cmake .. -G "MinGW Makefiles" 2>/dev/null || cmake ..
    else
        cmake ..
    fi
    
    # 编译
    if command_exists make; then
        make
    elif command_exists mingw32-make; then
        mingw32-make
    else
        cmake --build .
    fi
    
    cd ../..
    log_info "构建完成!"
}

# 运行程序
run_program() {
    log_info "启动程序..."
    echo ""
    
    if [ "$OS" = "windows" ]; then
        ./Backend/build/equivalence.exe "$@"
    else
        ./Backend/build/equivalence "$@"
    fi
}

# 显示帮助
show_help() {
    echo "用法: $0 [选项] [-- 程序参数]"
    echo ""
    echo "选项:"
    echo "  --no-install    跳过依赖自动安装（需已手动安装 cmake / make / g++）"
    echo "  --build-only    只构建，不运行程序"
    echo "  --run-only      只运行已有构建产物，不重新构建"
    echo "  -h, --help      显示此帮助信息"
    echo ""
    echo "示例:"
    echo "  $0                        # 自动安装依赖 + 构建 + 运行"
    echo "  $0 --no-install           # 跳过安装，直接构建 + 运行"
    echo "  $0 --build-only           # 仅构建"
    echo "  $0 --run-only -f input.txt  # 仅运行，并透传参数给程序"
}

# 主流程
main() {
    # 解析脚本自身参数
    NO_INSTALL=0
    BUILD_ONLY=0
    RUN_ONLY=0
    PASS_ARGS=()

    while [[ $# -gt 0 ]]; do
        case "$1" in
            --no-install) NO_INSTALL=1; shift ;;
            --build-only) BUILD_ONLY=1; shift ;;
            --run-only)   RUN_ONLY=1;   shift ;;
            -h|--help)    show_help; exit 0 ;;
            --)           shift; PASS_ARGS+=("$@"); break ;;
            *)            PASS_ARGS+=("$1"); shift ;;
        esac
    done

    echo "========================================"
    echo "   等价关系计算程序 - 一键运行脚本"
    echo "========================================"
    echo ""
    
    detect_os
    
    if [ "$OS" = "unknown" ]; then
        log_error "不支持的操作系统"
        exit 1
    fi
    
    # 安装依赖（可通过 --no-install 跳过）
    if [ "$NO_INSTALL" -eq 0 ] && [ "$RUN_ONLY" -eq 0 ]; then
        install_compiler || { log_error "请手动安装 C++ 编译器后重新运行"; exit 1; }
        install_cmake    || { log_error "请手动安装 CMake 后重新运行: https://cmake.org/download/"; exit 1; }
        install_make     # Make 可选，build_project 中有 cmake --build 兜底
    else
        log_info "已跳过依赖安装步骤"
    fi
    
    # 构建
    if [ "$RUN_ONLY" -eq 0 ]; then
        build_project
    else
        log_info "已跳过构建步骤（--run-only）"
    fi
    
    # 运行
    if [ "$BUILD_ONLY" -eq 0 ]; then
        run_program "${PASS_ARGS[@]}"
    else
        log_info "构建完成，已跳过运行步骤（--build-only）"
    fi
}

main "$@"
