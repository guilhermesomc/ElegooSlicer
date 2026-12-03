#include "TelemetryEvents.hpp"
// No event payload construction, model inspection, or file metadata collection.
namespace Slic3r { namespace GUI { namespace TelemetryEvents {
void report_slice_started() {}
void report_slice_completed(PartPlate& plate, const Print& print,
                           const GCodeProcessorResult& result) {}
void report_slice_completed(BackgroundSlicingProcess& background_process) {}
void report_app_launch_performance() {}
void report_app_launch() {}
void report_app_open_source(const std::string& launch_target) {}
void report_model_import(const std::vector<boost::filesystem::path>& input_files,
                        const std::vector<size_t>& imported_object_indices,
                        const Model& model, PartPlateList& partplate_list,
                        int64_t import_duration_ms) {}
void report_printer_manual_connect(const PrinterNetworkInfo& printer_info,
                                  int error_code, int64_t connect_duration_ms) {}
void report_printer_list_snapshot(const std::vector<PrinterNetworkInfo>& printer_list) {}
void report_printer_file_transfer(const std::string& file_path,
                                 const PrinterNetworkInfo& printer_info,
                                 int64_t duration_ms,
                                 int error_code) {}
void report_print_job_start(const std::string& print_source,
                           const PrinterNetworkInfo& printer_info,
                           int error_code) {}
void report_login_click() {}
void report_printer_command_delivery(const nlohmann::json& content) {}
void report_print_job_start(const nlohmann::json& content) {}
void report_event(const std::string& event_name,
                 const nlohmann::json& content,
                 const std::string& page_name) {}
} } }
