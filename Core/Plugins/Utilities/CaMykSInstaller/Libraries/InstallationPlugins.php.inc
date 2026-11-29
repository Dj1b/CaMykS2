<?php
/**
 * @brief CaMykSInstaller utility plugin, InstallationPlugins library.
 * @details Plugin / Utility Library
 * @author CaMykS Team <camyks.contact@gmail.com>
 * @version 1.0pre1
 * @date Creation: Nov 2026
 * @date Modification: Nov 2026
 * @copyright 2026 CaMykS Team
 * @note This program is distributed as is - WITHOUT ANY WARRANTY;
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 */

namespace CaMykS2\Plugins\Utilities\CaMykSInstaller;

/**
 * InstallationPlugins class.
 */
final class InstallationPlugins {

    /**
     * Return list of plugins to install.
     * @return array
     */
    public static function get_defaultList(): array {
        return array(
            'Component' => array(),
            'Module'    => array(
                'SystemLogManager'              => 'System',
                'SystemConfigurationManager'    => 'System',
                'SystemAdministratorManager'    => 'System',
                'SystemPrivacyPolicyManager'    => 'System',
                'SystemSessionManager'          => 'System',
                'SystemSitePageManager'         => 'System',
                'SystemUniqueIdManager'         => 'System',
            ),
            'Template'  => array(
                'AdminPage'                     => 'System',
            ),
            'Theme'     => array(),
        );
    }
}
?>
